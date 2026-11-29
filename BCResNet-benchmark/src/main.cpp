
// =============================================================================
//  Live Voice Command - Heltec LoRa32 V2 + INMP441 and Offline
//  BCResNet | 17 commands | submitted with Algerian Darja
//  Engine: Edge Impulse EON Compiled INT8
// =============================================================================
// This code with clean LOG 
// Now this project work excellent. However, if you have some notes about how to optimize well the loop to act faster and more smooth, please contact me .

#include <Arduino.h>
#include <driver/i2s.h>
#include <esp_now.h>
#include <esp_event.h>
#include <esp_heap_caps.h>
#include <esp_idf_version.h>
#include <esp_netif.h>
#include <esp_wifi.h>
#include <math.h>
#include <nvs_flash.h>
#include <string.h>
#include <Wire.h>
#include <SSD1306Wire.h>

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(4, 0, 0)
#define I2S_COMM_FORMAT_PHILIPS I2S_COMM_FORMAT_STAND_I2S
#else
#define I2S_COMM_FORMAT_PHILIPS I2S_COMM_FORMAT_I2S
#endif

#ifndef SDA_OLED
#define SDA_OLED 4
#endif

#ifndef SCL_OLED
#define SCL_OLED 15
#endif

#ifndef RST_OLED
#define RST_OLED 16
#endif

#define EI_PORTING_ARDUINO 1
#include "edge-impulse-sdk/classifier/ei_run_classifier.h"

// Hardware
SSD1306Wire display(0x3C, SDA_OLED, SCL_OLED);

static constexpr i2s_port_t I2S_PORT = I2S_NUM_0;
static constexpr int I2S_SCK = 32;
static constexpr int I2S_WS = 33;
static constexpr int I2S_SD = 36;

static constexpr int SAMPLE_RATE = EI_CLASSIFIER_FREQUENCY;
static constexpr size_t AUDIO_SAMPLES = EI_CLASSIFIER_RAW_SAMPLE_COUNT;
static constexpr size_t VAD_CHUNK = SAMPLE_RATE / 10; // 100 ms
static constexpr int PRE_ROLL_MS = 300;
static constexpr size_t PRE_ROLL_SAMPLES = (SAMPLE_RATE * PRE_ROLL_MS) / 1000;

static constexpr float VAD_THRESHOLD = 150.0f;
static constexpr float NOISE_THRESHOLD = 0.80f;
// ESP-NOW command transport
static constexpr uint8_t ESPNOW_CHANNEL = 1;
static constexpr uint32_t ESPNOW_MAGIC = 0x4252434EUL; // BRCN
static constexpr uint8_t ESPNOW_VERSION = 1;
static constexpr uint8_t ESPNOW_TYPE_COMMAND = 1;
static constexpr uint8_t ESPNOW_TYPE_ACK = 2;
static constexpr const char *ESPNOW_SHARED_TOKEN = "BCRESNET_PFE2026";
static constexpr uint32_t ESPNOW_SEND_TIMEOUT_MS = 250;
static constexpr uint32_t ESPNOW_ACK_TIMEOUT_MS = 1000;
static constexpr uint32_t ESPNOW_COMMAND_COOLDOWN_MS = 1500;

static const uint8_t ESPNOW_BROADCAST_MAC[6] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

struct __attribute__((packed)) EspNowCommandPacket {
    uint32_t magic;
    uint8_t version;
    uint8_t type;
    uint16_t sequence;
    char token[20];
    char label[24];
    uint16_t confidence_permille;
};

static_assert(sizeof(EspNowCommandPacket) <= ESP_NOW_MAX_DATA_LEN,
              "ESP-NOW command packet is too large.");

static bool espnow_started = false;
static bool espnow_platform_ready = false;
static bool espnow_wifi_started = false;
static volatile bool espnow_send_done = false;
static volatile bool espnow_send_ok = false;
static volatile bool espnow_ack_received = false;
static volatile uint32_t espnow_ack_received_us = 0;
static uint32_t espnow_last_tx_ack_us = 0;
static uint32_t espnow_last_end_to_end_us = 0;
static bool espnow_timing_valid = false;
static uint16_t espnow_sequence = 0;
static uint16_t espnow_wait_sequence = 0;
static uint32_t espnow_last_send_ms = 0;
static char espnow_last_sent_label[32] = { 0 };
static char espnow_status_line[32] = "ESP-NOW standby";

// 
// reporting metrics
// 
static constexpr const char *METRIC_FRAMEWORK = "Edge Impulse EON";
static constexpr const char *METRIC_MODEL = "BCResNet";
static constexpr float METRIC_ACCURACY_PERCENT = -1.0f;
static constexpr const char *METRIC_ACCURACY_SOURCE =
    "N/A: validation accuracy was not found in the local export or notes";

static constexpr size_t METRIC_NN_ARENA_BYTES =
    EI_CLASSIFIER_TFLITE_LARGEST_ARENA_SIZE;
static constexpr size_t METRIC_AUDIO_BYTES =
    (AUDIO_SAMPLES + PRE_ROLL_SAMPLES) * sizeof(int16_t);

static float bytes_to_kb(size_t bytes) {
    return bytes / 1024.0f;
}

static float metric_full_flash_kb() {
    return ESP.getSketchSize() / 1024.0f;
}

static float metric_arena_kb() {
    return bytes_to_kb(METRIC_NN_ARENA_BYTES);
}

static float metric_audio_kb() {
    return bytes_to_kb(METRIC_AUDIO_BYTES);
}

static float metric_free_heap_kb() {
    return ESP.getFreeHeap() / 1024.0f;
}

static bool has_metric_accuracy() {
    return METRIC_ACCURACY_PERCENT >= 0.0f;
}

static void print_metric_header() {
    
}

static void print_metric_boot_summary() {
    print_metric_header();

    if (has_metric_accuracy()) {
        
    }
    else {
        
    }
    
}

static void print_metric_row(int nn_time_ms) {
    if (has_metric_accuracy()) {
        
    }
    else {
        
    }
}

static constexpr int COMMAND_LED_PIN = 23;
static constexpr int COMMAND_LED_ON = HIGH;
static constexpr int COMMAND_LED_OFF = LOW;

static_assert(EI_CLASSIFIER_SENSOR == EI_CLASSIFIER_SENSOR_MICROPHONE,
              "This firmware expects a microphone Edge Impulse model.");
static_assert(EI_CLASSIFIER_RAW_SAMPLES_PER_FRAME == 1,
              "This firmware expects mono audio samples.");
static_assert(AUDIO_SAMPLES > (PRE_ROLL_SAMPLES + VAD_CHUNK),
              "The model audio window is too short for the VAD pre-roll.");

// Audio buffers
static int16_t audio_buffer[AUDIO_SAMPLES];
static int16_t *pre_buffer = nullptr;
static size_t pre_buf_idx = 0;

static inline int min_int(int a, int b) {
    return (a < b) ? a : b;
}

bool pre_buffer_init() {
    pre_buffer = (int16_t *)heap_caps_malloc(PRE_ROLL_SAMPLES * sizeof(int16_t),
                                             MALLOC_CAP_8BIT | MALLOC_CAP_INTERNAL);
    if (pre_buffer == nullptr) {
        
        return false;
    }

    memset(pre_buffer, 0, PRE_ROLL_SAMPLES * sizeof(int16_t));
    
    return true;
}

// I2S

bool i2s_init() {
    i2s_config_t cfg = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_RIGHT,
        .communication_format = I2S_COMM_FORMAT_PHILIPS,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 8,
        .dma_buf_len = 1024,
        .use_apll = false,
        .tx_desc_auto_clear = false,
        .fixed_mclk = 0
    };

    i2s_pin_config_t pins = {
        .bck_io_num = I2S_SCK,
        .ws_io_num = I2S_WS,
        .data_out_num = I2S_PIN_NO_CHANGE,
        .data_in_num = I2S_SD
    };

    esp_err_t err = i2s_driver_install(I2S_PORT, &cfg, 0, nullptr);
    if (err != ESP_OK) {
        
        return false;
    }

    err = i2s_set_pin(I2S_PORT, &pins);
    if (err != ESP_OK) {
        
        i2s_driver_uninstall(I2S_PORT);
        return false;
    }

    i2s_zero_dma_buffer(I2S_PORT);
    return true;
}

int read_i2s_chunk(int16_t *dest, int num_samples) {
    static int32_t raw[512];
    int idx = 0;

    while (idx < num_samples) {
        size_t bytes_read = 0;
        int to_read = min_int(512, num_samples - idx);
        esp_err_t err = i2s_read(I2S_PORT, raw, to_read * sizeof(int32_t),
                                 &bytes_read, portMAX_DELAY);
        if (err != ESP_OK) {
            
            break;
        }

        int got = bytes_read / sizeof(int32_t);
        for (int i = 0; i < got && idx < num_samples; i++) {
            dest[idx++] = (int16_t)(raw[i] >> 14);
        }
    }

    return idx;
}

// Audio 

float compute_rms(const int16_t *buf, size_t len) {
    float sum = 0.0f;

    for (size_t i = 0; i < len; i++) {
        float s = (float)buf[i];
        sum += s * s;
    }

    return sqrtf(sum / (float)len);
}

void feed_pre_buffer(const int16_t *chunk, size_t len) {
    for (size_t i = 0; i < len; i++) {
        pre_buffer[pre_buf_idx] = chunk[i];
        pre_buf_idx = (pre_buf_idx + 1) % PRE_ROLL_SAMPLES;
    }
}

void flush_pre_buffer_to_audio() {
    for (size_t i = 0; i < PRE_ROLL_SAMPLES; i++) {
        size_t src = (pre_buf_idx + i) % PRE_ROLL_SAMPLES;
        audio_buffer[i] = pre_buffer[src];
    }
}

static int audio_get_data(size_t offset, size_t length, float *out_ptr) {
    for (size_t i = 0; i < length; i++) {
        out_ptr[i] = (float)audio_buffer[offset + i];
    }

    return 0;
}

// 
// ESP-NOW helpers
// 
void espnow_set_status(const char *status) {
    snprintf(espnow_status_line, sizeof(espnow_status_line), "%s", status);
}

void format_mac(const uint8_t *mac, char *out, size_t out_len) {
    snprintf(out, out_len, "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

bool is_allowed_remote_command_label(const char *label) {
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

    if (label == nullptr || label[0] == '\0') {
        return false;
    }

    for (const char *allowed_label : allowed_labels) {
        if (strcmp(label, allowed_label) == 0) {
            return true;
        }
    }

    return false;
}

void on_espnow_sent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    (void)mac_addr;
    espnow_send_ok = (status == ESP_NOW_SEND_SUCCESS);
    espnow_send_done = true;
}

void on_espnow_receive(const uint8_t *mac_addr, const uint8_t *data, int len) {
    (void)mac_addr;

    if (len != (int)sizeof(EspNowCommandPacket)) {
        return;
    }

    EspNowCommandPacket packet;
    memcpy(&packet, data, sizeof(packet));

    if (packet.magic != ESPNOW_MAGIC ||
        packet.version != ESPNOW_VERSION ||
        packet.type != ESPNOW_TYPE_ACK ||
        packet.sequence != espnow_wait_sequence ||
        strncmp(packet.token, ESPNOW_SHARED_TOKEN, sizeof(packet.token)) != 0) {
        return;
    }

    // Timestamp the matching ACK at callback arrival.
    espnow_ack_received_us = micros();
    espnow_ack_received = true;
}

bool espnow_prepare_platform() {
    if (espnow_platform_ready) {
        return true;
    }

    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        err = nvs_flash_init();
    }
    if (err != ESP_OK) {
        
        espnow_set_status("ESP-NOW NVS fail");
        return false;
    }

    err = esp_netif_init();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        
        espnow_set_status("ESP-NOW netif fail");
        return false;
    }

    err = esp_event_loop_create_default();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        
        espnow_set_status("ESP-NOW event fail");
        return false;
    }

    espnow_platform_ready = true;
    return true;
}

bool espnow_start_wifi() {
    if (espnow_wifi_started) {
        return true;
    }

    if (!espnow_prepare_platform()) {
        return false;
    }

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_err_t err = esp_wifi_init(&cfg);
    if (err != ESP_OK && err != ESP_ERR_WIFI_INIT_STATE) {
        
        espnow_set_status("ESP-NOW WiFi fail");
        return false;
    }

    esp_wifi_set_storage(WIFI_STORAGE_RAM);
    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_ps(WIFI_PS_NONE);

    err = esp_wifi_start();
    if (err != ESP_OK && err != ESP_ERR_WIFI_CONN) {
        
        espnow_set_status("ESP-NOW WiFi fail");
        return false;
    }

    espnow_wifi_started = true;
    return true;
}

bool espnow_start() {
    if (espnow_started) {
        return true;
    }

    if (!espnow_start_wifi()) {
        return false;
    }

    esp_err_t err = esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);
    if (err != ESP_OK) {
        
        espnow_set_status("ESP-NOW no channel");
        esp_wifi_stop();
        esp_wifi_deinit();
        espnow_wifi_started = false;
        return false;
    }

    err = esp_now_init();
    if (err != ESP_OK) {
        
        espnow_set_status("ESP-NOW init fail");
        esp_wifi_stop();
        esp_wifi_deinit();
        espnow_wifi_started = false;
        return false;
    }

    esp_now_register_send_cb(on_espnow_sent);
    esp_now_register_recv_cb(on_espnow_receive);

    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, ESPNOW_BROADCAST_MAC, sizeof(ESPNOW_BROADCAST_MAC));
    peer.channel = ESPNOW_CHANNEL;
    peer.encrypt = false;

    if (!esp_now_is_peer_exist(ESPNOW_BROADCAST_MAC)) {
        err = esp_now_add_peer(&peer);
        if (err != ESP_OK) {
            
            esp_now_deinit();
            esp_wifi_stop();
            esp_wifi_deinit();
            espnow_wifi_started = false;
            espnow_set_status("ESP-NOW peer fail");
            return false;
        }
    }

    espnow_started = true;
    espnow_set_status("ESP-NOW ready");
    uint8_t local_mac[6] = { 0 };
    char local_mac_text[18] = { 0 };
    esp_wifi_get_mac(WIFI_IF_STA, local_mac);
    format_mac(local_mac, local_mac_text, sizeof(local_mac_text));
    
    return true;
}

void espnow_stop() {
    if (!espnow_started) {
        return;
    }

    esp_now_unregister_send_cb();
    esp_now_unregister_recv_cb();
    esp_now_deinit();
    esp_wifi_stop();
    esp_wifi_deinit();
    espnow_started = false;
    espnow_wifi_started = false;
    
}

bool espnow_send_command(const char *label, float confidence,
                          uint32_t inference_start_us) {
    if (!is_allowed_remote_command_label(label)) {
        espnow_set_status("ESP-NOW blocked");
        
        return false;
    }

    uint32_t now = millis();
    if (strcmp(label, espnow_last_sent_label) == 0 &&
        (uint32_t)(now - espnow_last_send_ms) < ESPNOW_COMMAND_COOLDOWN_MS) {
        espnow_set_status("ESP-NOW cooldown");
        
        return false;
    }

    if (!espnow_start()) {
        
        return false;
    }

    EspNowCommandPacket packet = {};
    packet.magic = ESPNOW_MAGIC;
    packet.version = ESPNOW_VERSION;
    packet.type = ESPNOW_TYPE_COMMAND;
    packet.sequence = ++espnow_sequence;
    snprintf(packet.token, sizeof(packet.token), "%s", ESPNOW_SHARED_TOKEN);
    snprintf(packet.label, sizeof(packet.label), "%s", label);
    packet.confidence_permille = (uint16_t)(confidence * 1000.0f + 0.5f);

    espnow_wait_sequence = packet.sequence;
    espnow_send_done = false;
    espnow_send_ok = false;
    espnow_ack_received = false;
    espnow_ack_received_us = 0;
    espnow_last_tx_ack_us = 0;
    espnow_last_end_to_end_us = 0;
    espnow_timing_valid = false;

    // Start the radio round-trip timer immediately before esp_now_send().
    const uint32_t tx_start_us = micros();
    esp_err_t err = esp_now_send(ESPNOW_BROADCAST_MAC,
                                 (const uint8_t *)&packet,
                                 sizeof(packet));
    if (err != ESP_OK) {
        
        espnow_set_status("ESP-NOW send fail");
        espnow_stop();
        return false;
    }

    uint32_t start = millis();
    while (!espnow_send_done &&
           (uint32_t)(millis() - start) < ESPNOW_SEND_TIMEOUT_MS) {
        delay(5);
    }

    if (!espnow_send_done || !espnow_send_ok) {
        espnow_set_status("ESP-NOW send fail");
        
        espnow_stop();
        return false;
    }

    start = millis();
    while (!espnow_ack_received &&
           (uint32_t)(millis() - start) < ESPNOW_ACK_TIMEOUT_MS) {
        delay(10);
    }

    snprintf(espnow_last_sent_label, sizeof(espnow_last_sent_label), "%s", label);
    espnow_last_send_ms = millis();

    bool ack_ok = espnow_ack_received;
    if (ack_ok) {
        // Use callback arrival time, not the later polling-loop time.
        const uint32_t ack_time_us = espnow_ack_received_us;
        espnow_last_tx_ack_us = (uint32_t)(ack_time_us - tx_start_us);
        espnow_last_end_to_end_us =
            (uint32_t)(ack_time_us - inference_start_us);
        espnow_timing_valid = true;

        espnow_set_status("ESP-NOW ACK OK");
        
    }
    else {
        espnow_set_status("ESP-NOW no ACK");
        
    }

    espnow_stop();
    return ack_ok;
}

// 
// Commands
// 
const char *apply_command_action(const char *label) {
    if (strcmp(label, "chaal-dow") == 0) {
        digitalWrite(COMMAND_LED_PIN, COMMAND_LED_ON);
        return "LED ON";
    }

    if ((strcmp(label, "tafi-dow") == 0) ||
        (strcmp(label, "tafi-daw") == 0)) {
        digitalWrite(COMMAND_LED_PIN, COMMAND_LED_OFF);
        return "LED OFF";
    }

    return nullptr;
}

void show_status(const String &line1, const String &line2 = "",
                 const String &line3 = "", const String &line4 = "") {
    display.clear();
    display.setFont(ArialMT_Plain_10);
    display.drawString(0, 0, line1);
    display.drawString(0, 16, line2);
    display.drawString(0, 32, line3);
    display.drawString(0, 48, line4);
    display.display();
}

// 
// Setup
// 
void setup() {

    pinMode(COMMAND_LED_PIN, OUTPUT);
    digitalWrite(COMMAND_LED_PIN, COMMAND_LED_OFF);

    pinMode(RST_OLED, OUTPUT);
    digitalWrite(RST_OLED, LOW);
    delay(50);
    digitalWrite(RST_OLED, HIGH);

    display.init();
    display.flipScreenVertically();
    display.setFont(ArialMT_Plain_10);
    show_status("BCResNet booting", "Initializing...");

    if (!pre_buffer_init()) {
        show_status("Audio RAM failed", "Pre-roll allocation", "Check audio memory");
        while (true) {
            delay(1000);
        }
    }

    if (!i2s_init()) {
        show_status("I2S init failed", "Check INMP441 pins", "Check I2S configuration");
        while (true) {
            delay(1000);
        }
    }

    run_classifier_init();

    print_metric_boot_summary();

    memset(pre_buffer, 0, PRE_ROLL_SAMPLES * sizeof(int16_t));

    show_status("BCResNet READY", "Say a command...",
                String(EI_CLASSIFIER_LABEL_COUNT) + " Darja commands",
                String(espnow_status_line));
}

// 
// Loop
// 
void loop() {
    static int16_t chunk[VAD_CHUNK];

    int got = read_i2s_chunk(chunk, VAD_CHUNK);
    if (got != (int)VAD_CHUNK) {
        delay(20);
        return;
    }

    float rms = compute_rms(chunk, VAD_CHUNK);
    feed_pre_buffer(chunk, VAD_CHUNK);

    if (rms < VAD_THRESHOLD) {
        static int oled_tick = 0;
        if (++oled_tick >= 5) {
            oled_tick = 0;
            show_status("LISTENING...",
                        String("RMS: ") + String(rms, 0),
                        String("Threshold: ") + String(VAD_THRESHOLD, 0),
                        "Say a command!");
        }
        return;
    }

    show_status("RECORDING...", "Keep speaking!");

    flush_pre_buffer_to_audio();

    size_t write_pos = PRE_ROLL_SAMPLES;
    int chunk_to_copy = min_int((int)VAD_CHUNK, (int)(AUDIO_SAMPLES - write_pos));
    memcpy(audio_buffer + write_pos, chunk, chunk_to_copy * sizeof(int16_t));
    write_pos += chunk_to_copy;

    int remaining = (int)(AUDIO_SAMPLES - write_pos);
    if (remaining > 0) {
        read_i2s_chunk(audio_buffer + write_pos, remaining);
    }

    float full_rms = compute_rms(audio_buffer, AUDIO_SAMPLES);

    show_status("THINKING...", "BCResNet...");

    signal_t signal;
    signal.total_length = AUDIO_SAMPLES;
    signal.get_data = &audio_get_data;

    ei_impulse_result_t result = { 0 };
    uint32_t t_start = micros();
    EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);
    uint32_t total_us = micros() - t_start;

    if (err != EI_IMPULSE_OK) {
        
        show_status("Inference failed", String("err=") + String((int)err));
        delay(500);
        return;
    }

    int best_idx = 0;
    float best_val = result.classification[0].value;
    for (int i = 1; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
        if (result.classification[i].value > best_val) {
            best_val = result.classification[i].value;
            best_idx = i;
        }
    }

    const char *label = result.classification[best_idx].label;
    bool is_noise = (best_val < NOISE_THRESHOLD) || (strcmp(label, "noise") == 0);

    int total_ms = (int)((total_us + 500) / 1000);
    int model_ms = result.timing.classification;
    int dsp_ms = result.timing.dsp;

    print_metric_row(model_ms);

    if (is_noise) {
        
        show_status("No command",
                    String(label) + " " + String(best_val * 100.0f, 0) + "%",
                    String("Model: ") + String(model_ms) + "ms",
                    "Try again...");
        delay(800);
    }
    else {

        for (int i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
            
        }

        const char *action = apply_command_action(label);
        if (action != nullptr) {
            
        }
        bool remote_ok = espnow_send_command(label, best_val, t_start);

        if (remote_ok && espnow_timing_valid) {

        }
        else {

        }

        display.clear();
        display.setFont(ArialMT_Plain_16);
        display.drawString(0, 0, String(label));
        display.setFont(ArialMT_Plain_10);
        display.drawString(0, 22, String(best_val * 100.0f, 1) + "% confidence");

        String action_line = (action != nullptr)
            ? String(action)
            : String("Model: ") + String(model_ms) + "ms";
        display.drawString(0, 36, action_line);
        display.drawString(0, 48, String(espnow_status_line));
        display.display();
        delay(2000);
    }

    memset(pre_buffer, 0, PRE_ROLL_SAMPLES * sizeof(int16_t));
    pre_buf_idx = 0;
}

