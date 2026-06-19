#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <string.h>
#include "SSD1306Wire.h"  // ThingPulse – ESP8266 and ESP32 OLED driver for SSD1306

/*
    ASCII Wiring Diagram (low-voltage side + mains switching)

    Recommended: use a 5V relay MODULE (contains transistor + diode).

    ESP32 (Heltec)                  Relay MODULE (5V)                220VAC Lamp
    -----------------               -----------------               ----------------
    GND --------------------------- DC- (GND of relay module)
    5V (regulated) ---------------- DC+ (power to relay module)
    GPIO26 ------------------------ IN  (control input)

    Relay module terminals (isolated from above):
    COM  --------------------------- Live (mains hot) IN
    NO   --------------------------- Live OUT to lamp
    NC   (unused)                   (closed when relay OFF)

    Lamp neutral ------------------- Neutral (mains) direct to lamp

    Notes:
    - Do NOT connect mains while wiring. Verify with multimeter first.
    - If you only have a raw 12V relay (no module), DO NOT drive it directly from the
        ESP32. You need a separate 12V supply and a transistor driver + flyback diode.
    - The small LED diode is NOT a flyback diode for a relay coil and should NOT be used
        as protection.
*/

// =============================================================================
//  BCResNet ESP-NOW Command Receiver
//  Platform : Heltec WiFi LoRa 32 V2  (ESP32-based)
//  Original : CBResNet-BL-slave (ESP8266 / NodeMCU)
//
//  What changed vs. the ESP8266 version:
//    - WiFi / ESP-NOW headers: WiFi.h + esp_now.h + esp_wifi.h
//    - recv callback: esp_now_recv_info_t* instead of uint8_t* mac
//    - send callback: esp_now_send_status_t  instead of uint8_t status
//    - add_peer: esp_now_peer_info_t struct  instead of flat args
//    - No esp_now_set_self_role() – not needed on ESP32
//    - Channel API: esp_wifi_set_channel()   instead of wifi_set_channel()
//    - Sleep API:   esp_wifi_set_ps()        instead of wifi_set_sleep_type()
//    - Onboard LED: GPIO25 (active-LOW)      on Heltec LoRa32 V2
//    - Added SSD1306 OLED (128×64, I2C) to show received label live
// =============================================================================

// ── ESP-NOW protocol constants (must match the master/sender) ────────────────
static constexpr uint8_t  ESPNOW_CHANNEL        = 1;
static constexpr uint32_t ESPNOW_MAGIC          = 0x4252434EUL; // "BRCN"
static constexpr uint8_t  ESPNOW_VERSION        = 1;
static constexpr uint8_t  ESPNOW_TYPE_COMMAND   = 1;
static constexpr uint8_t  ESPNOW_TYPE_ACK       = 2;
static constexpr const char *ESPNOW_SHARED_TOKEN = "BCRESNET_PFE2026";

// ── 220V Relay Pin (for lamp control) ────────────────────────────────────────
// Connect relay control pin here. Relay should be active-HIGH.
static constexpr int RELAY_PIN       = 22;  // Change this to your relay pin if different
static constexpr int RELAY_ON        = HIGH;
static constexpr int RELAY_OFF       = LOW;

// ── Heltec LoRa 32 V2 – built-in SSD1306 OLED (128×64) ─────────────────────
static constexpr int OLED_ADDR = 0x3C;
static constexpr int OLED_SDA  = 4;
static constexpr int OLED_SCL  = 15;
static constexpr int OLED_RST  = 16;   // must be toggled before display.init()

SSD1306Wire display(OLED_ADDR, OLED_SDA, OLED_SCL);

// ── ESP-NOW packet layout (identical to the master) ──────────────────────────
#ifndef ESP_NOW_MAX_DATA_LEN
#define ESP_NOW_MAX_DATA_LEN 250
#endif

struct __attribute__((packed)) EspNowCommandPacket {
    uint32_t magic;
    uint8_t  version;
    uint8_t  type;
    uint16_t sequence;
    char     token[20];
    char     label[24];
    uint16_t confidence_permille;
};

static_assert(sizeof(EspNowCommandPacket) <= ESP_NOW_MAX_DATA_LEN,
              "ESP-NOW command packet is too large.");

// ── Runtime state ─────────────────────────────────────────────────────────────
static uint32_t accepted_packets = 0;
static uint32_t rejected_packets = 0;

// =============================================================================
//  OLED helpers
// =============================================================================

void oled_reset() {
    // The RST pin must be pulled LOW then HIGH before the display is usable.
    pinMode(OLED_RST, OUTPUT);
    digitalWrite(OLED_RST, LOW);
    delay(50);
    digitalWrite(OLED_RST, HIGH);
    delay(50);
}

void oled_show_boot() {
    display.clear();
    display.setTextAlignment(TEXT_ALIGN_CENTER);

    display.setFont(ArialMT_Plain_16);
    display.drawString(64, 8, "BCResNet");

    display.setFont(ArialMT_Plain_10);
    display.drawString(64, 28, "ESP-NOW Receiver");
    display.drawString(64, 44, "Waiting for cmd...");

    display.display();
}

/**
 * Show only the received label – big, centered, easy to read from a distance.
 *
 *  ┌──────────────────────────┐
 *  │       BCResNet           │  ← small header
 *  │  ──────────────────────  │
 *  │                          │
 *  │      chaal-dow           │  ← label, 16 px font (large)
 *  │                          │
 *  │  ──────────────────────  │
 *  │     Conf: 94.5 %         │  ← confidence, small font
 *  └──────────────────────────┘
 */
void oled_show_label(const char *label, uint16_t confidence_permille) {
    display.clear();

    // ── Header row ──────────────────────────────────────────────────────────
    display.setFont(ArialMT_Plain_10);
    display.setTextAlignment(TEXT_ALIGN_CENTER);
    display.drawString(64, 0, "BCResNet");
    display.drawHorizontalLine(0, 12, 128);

    // ── Label – biggest font that fits ──────────────────────────────────────
    display.setFont(ArialMT_Plain_16);
    display.setTextAlignment(TEXT_ALIGN_CENTER);
    display.drawString(64, 20, String(label));

    // ── Divider + confidence ─────────────────────────────────────────────────
    display.drawHorizontalLine(0, 40, 128);

    display.setFont(ArialMT_Plain_10);
    display.setTextAlignment(TEXT_ALIGN_CENTER);

    char conf_str[20];
    snprintf(conf_str, sizeof(conf_str), "Conf: %.1f %%",
             confidence_permille / 10.0f);
    display.drawString(64, 43, conf_str);

    // ── Confidence progress bar ──────────────────────────────────────────────
    int bar_fill = (int)(confidence_permille * 116 / 1000);
    display.drawRect(6, 55, 116, 8);
    if (bar_fill > 0) {
        display.fillRect(6, 55, bar_fill, 8);
    }

    display.display();
}

// =============================================================================
//  Utility functions
// =============================================================================

void format_mac(const uint8_t *mac, char *out, size_t out_len) {
    snprintf(out, out_len, "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

bool is_allowed_command_label(const char *label) {
    // Darija voice command whitelist (identical to the original slave)
    static const char *const allowed_labels[] = {
        "afta7-elma",
        "chaal-clima",
        "chaal-dow",
        "chaal-tv",
        "eftah-garage",
        "eftah-gaz",
        "eftah-lbab",
        "eghlak-garage",
        "eghlak-gaz",
        "eghlak-lbab",
        "ekfel-elma",
        "tafi-clima",
        "tafi-daw",
        "tafi-disjoncteur",
        "tafi-tv",
        "talaa-disjoncteur"
    };

    if (label == nullptr || label[0] == '\0') return false;

    for (const char *allowed : allowed_labels) {
        if (strcmp(label, allowed) == 0) return true;
    }
    return false;
}

// =============================================================================
//  ESP-NOW peer management (ESP32 API uses esp_now_peer_info_t struct)
// =============================================================================

bool ensure_peer(const uint8_t *mac) {
    if (esp_now_is_peer_exist(mac)) return true;

    esp_now_peer_info_t peer_info = {};
    memcpy(peer_info.peer_addr, mac, 6);
    peer_info.channel = ESPNOW_CHANNEL;
    peer_info.encrypt = false;

    esp_err_t err = esp_now_add_peer(&peer_info);
    if (err != ESP_OK) {
        char mac_text[18];
        format_mac(mac, mac_text, sizeof(mac_text));
        Serial.printf("[ESP-NOW][ERROR] Could not add ACK peer %s err=%d\n",
                      mac_text, (int)err);
        return false;
    }
    return true;
}

void send_ack(const uint8_t *mac, const EspNowCommandPacket &request) {
    if (!ensure_peer(mac)) return;

    EspNowCommandPacket ack = {};
    ack.magic    = ESPNOW_MAGIC;
    ack.version  = ESPNOW_VERSION;
    ack.type     = ESPNOW_TYPE_ACK;
    ack.sequence = request.sequence;
    snprintf(ack.token, sizeof(ack.token), "%s", ESPNOW_SHARED_TOKEN);
    snprintf(ack.label, sizeof(ack.label), "%s", request.label);
    ack.confidence_permille = request.confidence_permille;

    esp_err_t err = esp_now_send(mac, reinterpret_cast<const uint8_t *>(&ack),
                                 sizeof(ack));
    if (err != ESP_OK) {
        Serial.printf("[ESP-NOW][WARN] ACK send failed seq=%u err=%d\n",
                      ack.sequence, (int)err);
    }
}

bool validate_packet(const EspNowCommandPacket &packet, const uint8_t *mac) {
    char mac_text[18];
    format_mac(mac, mac_text, sizeof(mac_text));

    if (packet.magic != ESPNOW_MAGIC) {
        Serial.printf("[SECURITY][REJECT] Bad magic from %s\n", mac_text);
        return false;
    }
    if (packet.version != ESPNOW_VERSION ||
        packet.type    != ESPNOW_TYPE_COMMAND) {
        Serial.printf("[SECURITY][REJECT] Bad version/type from %s v=%u type=%u\n",
                      mac_text, packet.version, packet.type);
        return false;
    }
    if (strncmp(packet.token, ESPNOW_SHARED_TOKEN, sizeof(packet.token)) != 0) {
        Serial.printf("[SECURITY][REJECT] Bad token from %s\n", mac_text);
        return false;
    }
    if (!is_allowed_command_label(packet.label)) {
        Serial.printf("[SECURITY][REJECT] Unknown label from %s: %s\n",
                      mac_text, packet.label);
        return false;
    }
    return true;
}

// =============================================================================
//  ESP-NOW callbacks
//  NOTE: This project uses arduino-esp32 v2.x (ESP-IDF 4.x), which still uses
//        the old flat-MAC signature: (const uint8_t *mac, const uint8_t *, int).
//        esp_now_recv_info_t is only available from ESP-IDF 5.x / arduino-esp32 v3.x.
// =============================================================================

void on_espnow_sent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    char mac_text[18];
    format_mac(mac_addr, mac_text, sizeof(mac_text));
    Serial.printf("[ESP-NOW] ACK to %s: %s\n", mac_text,
                  status == ESP_NOW_SEND_SUCCESS ? "sent" : "failed");
}

void on_espnow_receive(const uint8_t *mac,
                       const uint8_t *data, int len) {
    char mac_text[18];
    format_mac(mac, mac_text, sizeof(mac_text));

    // ── Length guard ─────────────────────────────────────────────────────────
    if (len != static_cast<int>(sizeof(EspNowCommandPacket))) {
        rejected_packets++;
        Serial.printf("[SECURITY][REJECT] Bad length from %s: %d (expected %u)\n",
                      mac_text, len, (unsigned)sizeof(EspNowCommandPacket));
        return;
    }

    EspNowCommandPacket packet;
    memcpy(&packet, data, sizeof(packet));

    // ── Security validation ───────────────────────────────────────────────────
    if (!validate_packet(packet, mac)) {
        rejected_packets++;
        return;
    }

    // ── Valid packet ──────────────────────────────────────────────────────────
    accepted_packets++;

    // ── Relay control based on command label ──────────────────────────────────
    if (strcmp(packet.label, "chaal-dow") == 0) {
        // Turn lamp ON and keep it ON
        digitalWrite(RELAY_PIN, RELAY_ON);
        Serial.println("[RELAY] Lamp ON (chaal-dow command)");
    }
    else if (strcmp(packet.label, "tafi-dow") == 0) {
        // Blink lamp (turn off via relay blink)
        for (int i = 0; i < 3; i++) {
            digitalWrite(RELAY_PIN, RELAY_OFF);
            delay(100);
            digitalWrite(RELAY_PIN, RELAY_ON);
            delay(100);
        }
        digitalWrite(RELAY_PIN, RELAY_OFF);  // End with lamp OFF
        Serial.println("[RELAY] Lamp blinked (tafi-dow command)");
    }

    // Update OLED with the received label
    oled_show_label(packet.label, packet.confidence_permille);

    Serial.printf("[CMD] seq=%u from=%s label=%s confidence=%u/1000\n",
                  packet.sequence,
                  mac_text,
                  packet.label,
                  packet.confidence_permille);
    Serial.printf("[STATS] accepted=%u rejected=%u free_heap=%u\n",
                  accepted_packets, rejected_packets,
                  (unsigned)ESP.getFreeHeap());

    send_ack(mac, packet);
}

// =============================================================================
//  Setup & Loop
// =============================================================================

void setup() {
    Serial.begin(115200);
    delay(500);

    // ── Relay (220V Lamp) ──────────────────────────────────────────────────────
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, RELAY_OFF);  // Start with lamp OFF

    // ── OLED ─────────────────────────────────────────────────────────────────
    oled_reset();
    display.init();
    display.flipScreenVertically();  // correct orientation for Heltec V2
    oled_show_boot();

    // ── Serial banner ─────────────────────────────────────────────────────────
    Serial.println();
    Serial.println("============================================================");
    Serial.println("  BCResNet ESP-NOW command receiver");
    Serial.println("  Heltec WiFi LoRa 32 V2 | ESP32 | OLED SSD1306");
    Serial.println("============================================================");

    // ── WiFi – STA mode, no AP association needed, just for ESP-NOW channel ──
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    esp_wifi_set_ps(WIFI_PS_NONE);                              // disable power-save
    esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);

    // ── ESP-NOW init ──────────────────────────────────────────────────────────
    esp_err_t err = esp_now_init();
    if (err != ESP_OK) {
        Serial.printf("[ERROR] esp_now_init failed: %d\n", (int)err);
        // Stop here if ESP-NOW initialization fails.
        while (true) {
            delay(500);
        }
    }

    esp_now_register_send_cb(on_espnow_sent);
    esp_now_register_recv_cb(on_espnow_receive);

    Serial.printf("[OK] ESP-NOW ready on channel %u\n", ESPNOW_CHANNEL);
    Serial.printf("[OK] MAC address: %s\n", WiFi.macAddress().c_str());
    Serial.printf("[OK] Shared token length: %u\n",
                  (unsigned)strlen(ESPNOW_SHARED_TOKEN));
    Serial.println("[OK] Waiting for BCResNet commands...");
}

void loop() {
    // Nothing to poll – ESP-NOW deliver packets via interrupts / callbacks.
    delay(1000);
}