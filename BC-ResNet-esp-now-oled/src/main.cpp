#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <string.h>
#include "SSD1306Wire.h"

static constexpr uint8_t  ESPNOW_CHANNEL        = 1;
static constexpr uint32_t ESPNOW_MAGIC          = 0x4252434EUL; 
static constexpr uint8_t  ESPNOW_VERSION        = 1;
static constexpr uint8_t  ESPNOW_TYPE_COMMAND   = 1;
static constexpr uint8_t  ESPNOW_TYPE_ACK       = 2;
static constexpr const char *ESPNOW_SHARED_TOKEN = "BCRESNET_PFE2026";

static constexpr int RELAY_PIN = 22;
static constexpr int RELAY_ON  = LOW;  // Relay low
static constexpr int RELAY_OFF = HIGH;  // relay high

// built-in OLED
static constexpr int OLED_ADDR = 0x3C;
static constexpr int OLED_SDA  = 4;
static constexpr int OLED_SCL  = 15;
static constexpr int OLED_RST  = 16;

SSD1306Wire display(OLED_ADDR, OLED_SDA, OLED_SCL);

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

static uint32_t accepted_packets = 0;
static uint32_t rejected_packets = 0;

// ---------------------------------------------------------------------------

void oled_reset() {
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

    display.setFont(ArialMT_Plain_10);
    display.setTextAlignment(TEXT_ALIGN_CENTER);
    display.drawString(64, 0, "BCResNet");
    display.drawHorizontalLine(0, 12, 128);

    display.setFont(ArialMT_Plain_16);
    display.drawString(64, 20, String(label));

    display.drawHorizontalLine(0, 40, 128);

    display.setFont(ArialMT_Plain_10);
    char conf_str[20];
    snprintf(conf_str, sizeof(conf_str), "Conf: %.1f %%", confidence_permille / 10.0f);
    display.drawString(64, 43, conf_str);

    int bar_fill = (int)(confidence_permille * 116 / 1000);
    display.drawRect(6, 55, 116, 8);
    if (bar_fill > 0) display.fillRect(6, 55, bar_fill, 8);

    display.display();
}

// ---------------------------------------------------------------------------

void format_mac(const uint8_t *mac, char *out, size_t out_len) {
    snprintf(out, out_len, "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}
// 16 command (noise is not here)
bool is_allowed_command_label(const char *label) {
    static const char *const allowed[] = {
        "afta7-elma",   "chaal-clima",      "chaal-dow",
        "chaal-tv",     "eftah-garage",     "eftah-gaz",
        "eftah-lbab",   "eghlak-garage",    "eghlak-gaz",
        "eghlak-lbab",  "ekfel-elma",       "tafi-clima",
        "tafi-daw",     "tafi-disjoncteur", "tafi-tv",
        "talaa-disjoncteur"
    };
    if (!label || label[0] == '\0') return false;
    for (const char *a : allowed)
        if (strcmp(label, a) == 0) return true;
    return false;
}

// ---------------------------------------------------------------------------

bool ensure_peer(const uint8_t *mac) {
    if (esp_now_is_peer_exist(mac)) return true;
    esp_now_peer_info_t info = {};
    memcpy(info.peer_addr, mac, 6);
    info.channel = ESPNOW_CHANNEL;
    info.encrypt = false;
    esp_err_t err = esp_now_add_peer(&info);
    if (err != ESP_OK) {
        char buf[18]; format_mac(mac, buf, sizeof(buf));
        Serial.printf("[ESP-NOW][ERROR] add peer %s err=%d\n", buf, (int)err);
        return false;
    }
    return true;
}

void send_ack(const uint8_t *mac, const EspNowCommandPacket &req) {
    if (!ensure_peer(mac)) return;
    EspNowCommandPacket ack = {};
    ack.magic    = ESPNOW_MAGIC;
    ack.version  = ESPNOW_VERSION;
    ack.type     = ESPNOW_TYPE_ACK;
    ack.sequence = req.sequence;
    snprintf(ack.token, sizeof(ack.token), "%s", ESPNOW_SHARED_TOKEN);
    snprintf(ack.label, sizeof(ack.label), "%s", req.label);
    ack.confidence_permille = req.confidence_permille;
    esp_err_t err = esp_now_send(mac, reinterpret_cast<const uint8_t *>(&ack), sizeof(ack));
    if (err != ESP_OK)
        Serial.printf("[ESP-NOW][WARN] ACK send failed seq=%u err=%d\n", ack.sequence, (int)err);
}

bool validate_packet(const EspNowCommandPacket &pkt, const uint8_t *mac) {
    char buf[18]; format_mac(mac, buf, sizeof(buf));
    if (pkt.magic != ESPNOW_MAGIC) {
        Serial.printf("[REJECT] Bad magic from %s\n", buf); return false;
    }
    if (pkt.version != ESPNOW_VERSION || pkt.type != ESPNOW_TYPE_COMMAND) {
        Serial.printf("[REJECT] Bad version/type from %s\n", buf); return false;
    }
    if (strncmp(pkt.token, ESPNOW_SHARED_TOKEN, sizeof(pkt.token)) != 0) {
        Serial.printf("[REJECT] Bad token from %s\n", buf); return false;
    }
    if (!is_allowed_command_label(pkt.label)) {
        Serial.printf("[REJECT] Unknown label '%s' from %s\n", pkt.label, buf); return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// arduino-esp32 v2.x callback signature (ESP-IDF 4.x)

void on_espnow_sent(const uint8_t *mac, esp_now_send_status_t status) {
    char buf[18]; format_mac(mac, buf, sizeof(buf));
    Serial.printf("[ESP-NOW] ACK to %s: %s\n", buf,
                  status == ESP_NOW_SEND_SUCCESS ? "ok" : "failed");
}

void on_espnow_receive(const uint8_t *mac, const uint8_t *data, int len) {
    char buf[18]; format_mac(mac, buf, sizeof(buf));

    if (len != static_cast<int>(sizeof(EspNowCommandPacket))) {
        rejected_packets++;
        Serial.printf("[REJECT] Bad length from %s: %d\n", buf, len);
        return;
    }

    EspNowCommandPacket pkt;
    memcpy(&pkt, data, sizeof(pkt));

    if (!validate_packet(pkt, mac)) { rejected_packets++; return; }
    accepted_packets++;

    if (strcmp(pkt.label, "chaal-dow") == 0) {
        digitalWrite(RELAY_PIN, RELAY_ON);
        Serial.println("[RELAY] ON");
    } else if (strcmp(pkt.label, "tafi-daw") == 0) {
        digitalWrite(RELAY_PIN, RELAY_OFF);
        Serial.println("[RELAY] OFF");
    }

    oled_show_label(pkt.label, pkt.confidence_permille);

    Serial.printf("[CMD] seq=%u from=%s label=%s conf=%u/1000\n",
                  pkt.sequence, buf, pkt.label, pkt.confidence_permille);
    Serial.printf("[STATS] accepted=%u rejected=%u heap=%u\n",
                  accepted_packets, rejected_packets, (unsigned)ESP.getFreeHeap());

    send_ack(mac, pkt);
}

// ---------------------------------------------------------------------------

void setup() {
    Serial.begin(115200);
    delay(500);

    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, RELAY_OFF);

    oled_reset();
    display.init();
    display.flipScreenVertically();
    oled_show_boot();

    Serial.println("\n============================================================");
    Serial.println("  BCResNet ESP-NOW receiver | Heltec LoRa 32 V2");
    Serial.println("============================================================");

    // STA mode is required for ESP-NOW — no AP association needed
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    esp_wifi_set_ps(WIFI_PS_NONE);
    esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);

    esp_err_t err = esp_now_init();
    if (err != ESP_OK) {
        Serial.printf("[ERROR] esp_now_init failed: %d\n", (int)err);
        while (true) delay(500);
    }

    esp_now_register_send_cb(on_espnow_sent);
    esp_now_register_recv_cb(on_espnow_receive);

    Serial.printf("[OK] channel=%u  MAC=%s\n",
                  ESPNOW_CHANNEL, WiFi.macAddress().c_str());
    Serial.println("[OK] Waiting for commands...");
}

void loop() {
    delay(1000);
}