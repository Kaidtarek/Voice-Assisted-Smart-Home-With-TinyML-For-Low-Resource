# BCResNet-v2 — Local Algerian Darja Voice Command Recognition on ESP32

> **PFE Project** — Local Algerian Darja keyword spotting for smart-home control using TinyML on a Heltec WiFi LoRa 32 V2 (ESP32).

---

## What This Project Is

This repository contains the training code, deployment firmware, and evaluation artifacts for a local voice command system built for Algerian Darja smart-home control. The system runs entirely on an ESP32 microcontroller — no Internet connection, no cloud API, no router.

The recognition model is a BCResNet-v2 inspired architecture, trained with Edge Impulse on a custom Algerian Darja dataset, exported as an INT8 EON-compiled TensorFlow Lite Micro model, and deployed on a **Heltec WiFi LoRa 32 V2** board with an **INMP441 I2S microphone**. After a command is recognized, it is transmitted wirelessly over **ESP-NOW** to a second ESP32 receiver board, which validates the packet, displays the result on its own OLED, and returns an ACK.

The project was developed as a PFE (end-of-study) thesis under the topic:
> *Local Algerian Darja Voice Command Recognition for Smart Home Control Using TinyML on ESP32*

---

## Why This Exists

Cloud-based voice assistants — Alexa, Google Assistant, and similar systems — require a reliable Internet connection, route audio through remote servers, add noticeable latency, and offer little to no support for Arabic dialects, especially Algerian Darja. For a smart-home system in an Algerian household, these limitations matter.

The scientific challenge this project addresses is straightforward: can a deep-learning keyword spotting model be made small enough to run on an ESP32-class device while still reaching acceptable accuracy for a 16-command Darja vocabulary? The answer from this prototype is yes, at 94.8% validation accuracy, with a complete per-command pipeline (MFCC + inference) running in roughly 1100 ms.

This is not a full speech recognition system. It is limited-vocabulary keyword spotting — 16 smart-home commands plus a noise class.

---

## Repository Structure

```
BCResNet/
├── train-script.py                  # Edge Impulse custom Keras training script (BCResNet-v2)
├── THESIS_WRITING_PROMPTS.md        # Chapter-by-chapter thesis writing guide (not for deployment)
├── fig_2_5_bcresnet_architecture.png
│
├── summary/                         # Edge Impulse screenshots and serial monitor logs
│   ├── sender-log.txt               # TinyML sender serial output (VAD, inference, ESP-NOW)
│   ├── receiver-logtxt              # ESP-NOW receiver serial output (ACK, stats, heap)
│   ├── training graph.png           # Training/validation accuracy and loss curves
│   ├── accuracy.png                 # Confusion matrix with per-class F1 scores
│   ├── metric.png                   # Weighted precision, recall, F1, ROC AUC
│   ├── MFCC.png                     # Edge Impulse MFCC DSP block parameters and output
│   ├── Impulse.png                  # Edge Impulse impulse design screenshot
│   ├── block-output.png             # Edge Impulse block output (model sizes, window counts)
│   ├── Data explorer + on-device performance.png
│   └── project-info.png             # Edge Impulse project dashboard (ID 996691)
│
├── BCResNet-benchmark/              # TinyML sender — PlatformIO firmware project
│   ├── platformio.ini               # Board config, build flags, OLED dep, partition
│   ├── platformio_edge_impulse.py   # Custom pre-build script for Edge Impulse sources
│   ├── IMPLEMENTATION_NOTES.md      # Deployment notes, build errors, fixes, wiring
│   ├── src/main.cpp                 # Main firmware: I2S, VAD, inference, OLED, ESP-NOW
│   └── lib/BCResNet/                # Edge Impulse export (SDK, model-parameters, tflite-model)
│
└── BC-ResNet-esp-now-oled/          # ESP-NOW receiver — second Heltec LoRa32 V2
    ├── platformio.ini               # Receiver board config and OLED dependency
    └── src/main.cpp                 # Receiver firmware: packet validation, OLED, ACK, GPIO
```

---

## Dataset

The dataset was collected specifically for this project and is not included in this repository.

| Item | Value |
|---|---|
| Speakers | 100 |
| Smart-home commands | 16 |
| Repetitions per speaker-command pair | 3 |
| Total command WAV files | 4,800 |
| Separate noise WAV files | 300 |
| Extra manual test WAV files | 16 |
| Edge Impulse local split | 4,416 training / 384 testing |
| Edge Impulse MFCC training windows | 4,652 |
| Audio format | 16 kHz, mono, WAV |
| Model window | 2 seconds (32,000 samples) |

Audio was recorded using [Reco](https://flathub.org/en/apps/com.github.ryonakano.reco) on Linux.

### Command Labels

The model classifies 17 classes (16 commands + noise):

| Label | Meaning (Darja smart-home command) |
|---|---|
| `afta7-elma` | Turn on the water |
| `chaal-clima` | Turn on the AC |
| `chaal-dow` | Turn on the light |
| `chaal-tv` | Turn on the TV |
| `eftah-garage` | Open the garage |
| `eftah-gaz` | Open the gas |
| `eftah-lbab` | Open the door |
| `eghlak-garage` | Close the garage |
| `eghlak-gaz` | Close the gas |
| `eghlak-lbab` | Close the door |
| `ekfel-elma` | Turn off the water |
| `tafi-clima` | Turn off the AC |
| `tafi-daw` | Turn off the light |
| `tafi-disjoncteur` | Turn off the breaker |
| `tafi-tv` | Turn off the TV |
| `talaa-disjoncteur` | Turn on the breaker |
| `noise` | Background / rejection class |

---

## Model Architecture — BCResNet-v2

The model is defined in [`train-script.py`](train-script.py). It takes MFCC features as input, passes them through a Conv1D stem, six broadcasted residual blocks with dilated convolutions, global average pooling, dropout, and a softmax output layer.

```
Input (MFCC features, shape: [frames, 13])
  └─ Conv1D stem (24 filters, kernel 1)
      └─ bc_block(filters=24, kernel=9, dilation=1)
      └─ bc_block(filters=32, kernel=9, dilation=2)
      └─ bc_block(filters=32, kernel=9, dilation=4)
      └─ bc_block(filters=48, kernel=9, dilation=8)
      └─ bc_block(filters=48, kernel=9, dilation=1)
      └─ bc_block(filters=48, kernel=9, dilation=2)
  └─ GlobalAveragePooling1D
  └─ Dropout (0.4)
  └─ Dense (17 classes, softmax)
```

Each `bc_block` applies a frequency branch (Conv1D 1×1) and a temporal branch (dilated causal Conv1D), adds their outputs, projects to the full filter size through another Conv1D, adds a residual skip connection, and applies BatchNormalization and ReLU. The original BCResNet paper refers to this structure as the "broadcasted residual" design.

**Training configuration:**

| Parameter | Value |
|---|---|
| Optimizer | Adam, lr = 0.001 |
| Loss | Categorical cross-entropy, label smoothing = 0.05 |
| Batch size | 32 |
| Max epochs | 120 |
| Early stopping | patience = 20, monitor val_accuracy |
| LR schedule | ReduceLROnPlateau, factor 0.5, patience 7, min_lr 1e-6 |

---

## MFCC Feature Extraction

Feature extraction is handled by the Edge Impulse MFCC DSP block.

| Parameter | Value |
|---|---|
| Coefficients | 13 |
| Frame length | 20 ms |
| Frame stride | 10 ms |
| Filter bank size | 32 |
| FFT length | 512 |
| Low frequency | 0 Hz |
| High frequency | 8000 Hz |
| Pre-emphasis | 0.98 |
| Normalization window | 101 |
| MFCC output size | 2,587 features |

---

## Training Results

All metrics are from the Edge Impulse held-out validation set.

| Metric | Value |
|---|---|
| Validation accuracy | **94.8%** |
| Validation loss | 0.25 |
| Weighted precision | 0.95 |
| Weighted recall | 0.95 |
| Weighted F1 score | **0.95** |
| ROC AUC | 1.00 |

**Per-class F1 scores** (from confusion matrix in `summary/accuracy.png`):

| Label | F1 |
|---|---|
| noise | 0.98 |
| afta7-elma | 0.97 |
| chaal-clima | 0.97 |
| chaal-dow | 0.97 |
| chaal-tv | 0.97 |
| tafi-clima | 0.97 |
| eftah-garage | 0.96 |
| eghlak-lbab | 0.96 |
| ekfel-elma | 0.96 |
| talaa-disjoncteur | 0.95 |
| eftah-gaz | 0.94 |
| tafi-disjoncteur | 0.94 |
| tafi-tv | 0.94 |
| eghlak-garage | 0.94 |
| eghlak-gaz | 0.92 |
| eftah-lbab | 0.91 |
| tafi-daw | **0.90** |

The two lowest scores — `tafi-daw` (0.90) and `eftah-lbab` (0.91) — belong to command groups that share verb prefixes, which is consistent with the prefix-confusion pattern reported in the KWS literature.

**Edge Impulse on-device estimates** (EON Compiler, Heltec LoRa32 V2 target):

| Metric | Value |
|---|---|
| Estimated inferencing time | 374 ms |
| Estimated peak RAM | 58.8 KB |
| Estimated flash | 79.3 KB |

Model export sizes from Edge Impulse:

| Format | Size |
|---|---|
| TFLite float32 | 134 KB |
| TFLite INT8 quantized | 68 KB |
| Keras h5 | 120 KB |

---

## Hardware

### TinyML Sender

| Component | Part |
|---|---|
| Board | Heltec WiFi LoRa 32 V2 (ESP32, 240 MHz, 4 MB flash) |
| Microphone | INMP441 I2S MEMS digital microphone |
| Display | Onboard SSD1306 OLED 128×64 |
| Local output | GPIO23 LED (light commands: chaal-dow / tafi-daw) |

**INMP441 wiring:**

| INMP441 Pin | Heltec GPIO | Signal |
|---|---|---|
| VDD | 3.3V | Power |
| GND | GND | Ground |
| SD | GPIO 36 | I2S serial data |
| SCK | GPIO 32 | I2S bit clock |
| WS | GPIO 33 | I2S word select |
| L/R | GND | Mono right channel |

OLED pins: SDA GPIO4, SCL GPIO15, RST GPIO16.

> **Note:** The INMP441 L/R pin must be tied to GND. If it is left floating, the microphone will produce no output.

### ESP-NOW Receiver

| Component | Part |
|---|---|
| Board | Second Heltec WiFi LoRa 32 V2 (ESP32) |
| Display | Onboard SSD1306 OLED (same pin mapping) |
| Output | GPIO25 onboard active-LOW LED + GPIO26 relay (optional) |

The receiver runs the `BC-ResNet-esp-now-oled` firmware and requires no microphone.

---

## Firmware — TinyML Sender (`BCResNet-benchmark`)

The sender firmware implements a VAD-triggered inference loop. It does not run the model continuously. The full cycle per command is:

1. Read 100 ms of I2S audio.
2. Compute RMS. If RMS < 150.0, stay in listening mode (OLED shows `LISTENING...`).
3. When RMS ≥ 150.0, start recording a 2-second model window (with 300 ms pre-roll buffer).
4. OLED shows `RECORDING... Keep speaking!`, then `THINKING...`.
5. Run `run_classifier()` (Edge Impulse EON model).
6. Find the best-scoring label.
7. Reject if score < 0.80 or label is `noise`.
8. Print timing and all 17 scores to serial.
9. Show accepted label on OLED.
10. Apply GPIO23 action for `chaal-dow` / `tafi-daw`.
11. Call `espnow_start()` → send command packet → wait for ACK → call `espnow_stop()`.

The ESP-NOW stack is started and stopped around each transmission to free heap for the next inference window. Bluetooth Classic was tested first but abandoned because its heap consumption prevented the TensorFlow Lite Micro tensor arena from allocating correctly.

**Key firmware constants:**

```cpp
VAD_CHUNK       = 100 ms
VAD_THRESHOLD   = 150.0  (RMS)
PRE_ROLL_MS     = 300
NOISE_THRESHOLD = 0.80
COMMAND_LED_PIN = GPIO23
ESP-NOW channel = 1
ACK timeout     = 1000 ms
Cooldown        = 1500 ms
```

---

## Firmware — ESP-NOW Receiver (`BC-ResNet-esp-now-oled`)

The receiver listens for ESP-NOW broadcast packets on channel 1. For each packet it receives, it:

1. Validates the exact packet length, magic number (`0x4252434E`), version, type, shared token (`BCRESNET_PFE2026`), and whether the label is in the allowed whitelist.
2. Rejects invalid packets (increments `rejected_packets` counter).
3. Displays the accepted label and a confidence progress bar on its OLED.
4. Blinks GPIO25 (active-LOW LED).
5. Unicasts an ACK back to the sender MAC.
6. Prints `[CMD]`, `[STATS]`, and heap info to serial.

The shared token is an application-level guard against accidental packets, not cryptographic security.

**ESP-NOW packet format (`EspNowCommandPacket`, 53 bytes packed):**

| Field | Type | Size | Value / Purpose |
|---|---|---|---|
| `magic` | uint32_t | 4 B | `0x4252434E` — BCResNet marker |
| `version` | uint8_t | 1 B | `1` |
| `type` | uint8_t | 1 B | `1` = COMMAND, `2` = ACK |
| `sequence` | uint16_t | 2 B | Incrementing counter per command |
| `token` | char[20] | 20 B | `"BCRESNET_PFE2026"` |
| `label` | char[24] | 24 B | Accepted command string |
| `confidence_permille` | uint16_t | 2 B | Score × 1000 (988 = 98.8%) |

---

## Benchmark Results

### Edge Impulse Estimates vs. Firmware Measurements

The Edge Impulse studio estimates reflect `run_classifier()` alone on the target without audio capture, OLED, or wireless stack. The firmware measurements come from the actual deployed system.

| Metric | Source | Value |
|---|---|---|
| Estimated inferencing time | Edge Impulse studio | 374 ms |
| Estimated peak RAM | Edge Impulse studio | 58.8 KB |
| Estimated flash (model only) | Edge Impulse studio | 79.3 KB |
| Sender runtime sketch (`ESP.getSketchSize()`) | `sender-log.txt` METRIC_ROW | **866.86 KB** |
| Sender flash (PlatformIO linker) | PlatformIO build output | 881,085 bytes (~860 KB) |
| Sender static RAM (PlatformIO linker) | PlatformIO build output | 120,944 bytes (~118 KB) |
| Tensor arena | METRIC_ROW / model_metadata.h | **67.11 KB** (68,723 bytes) |
| Audio buffers | METRIC_ROW | **71.88 KB** |
| Neural network classification time | `[INF] MODEL=809ms` | **809 ms** |
| DSP/MFCC feature extraction (run 1) | `[INF] DSP/MFCC=294ms` | 294 ms |
| DSP/MFCC feature extraction (run 2–3) | `[INF] DSP/MFCC=303ms` | 303 ms |
| Total per-command pipeline (run 1) | `[INF] TOTAL=1103ms` | **1103 ms** |
| Total per-command pipeline (run 2–3) | `[INF] TOTAL=1112ms` | **1112 ms** |
| Sender free heap after ESP-NOW stop | `[ESP-NOW] Stopped` line | 149,892 bytes |
| Sender largest free block after ESP-NOW stop | `[ESP-NOW] Stopped` line | 57.99 KB |
| Receiver flash (PlatformIO linker) | PlatformIO build output | 768,441 bytes (23.0%) |
| Receiver static RAM (PlatformIO linker) | PlatformIO build output | 43,952 bytes (13.4%) |
| Receiver runtime free heap | `[STATS]` lines, `receiver-logtxt` | 254,716–254,756 bytes |

> **Timing note:** Do not add DSP and MODEL times together with TOTAL. The TOTAL line already includes both DSP/MFCC extraction (294–303 ms) and neural network classification (809 ms) plus minor overhead. The 374 ms Edge Impulse estimate and the 809 ms firmware MODEL time measure different things and should not be compared directly.

The larger flash usage relative to the Edge Impulse 79.3 KB estimate comes from the TensorFlow Lite Micro operator kernels, ESP-NN, ESP-DSP, the OLED driver, and the ESP-NOW initialization code, none of which are counted in the studio's model-only estimate.

---

## Live Functional Test Evidence

The following table summarizes the serial log evidence from two separate test sessions.

**Sender log** (`summary/sender-log.txt`):

| # | Label | Score | Outcome | ACK |
|---|---|---|---|---|
| 1 | `chaal-dow` | 988/1000 (98.8%) | Accepted | seq=1 confirmed |
| 2 | `talaa-disjoncteur` | 390/1000 (39.0%) | **REJECTED** (below 0.80 threshold) | — |
| 3 | `talaa-disjoncteur` | 988/1000 (98.8%) | Accepted | seq=2 confirmed |

**Receiver log** (`summary/receiver-logtxt`):

| seq | Label | Confidence | Outcome | ACK sent to |
|---|---|---|---|---|
| 1 | `talaa-disjoncteur` | 957/1000 (95.7%) | Accepted | 94:B9:7E:FE:E4:A0 |
| 2 | `eftah-lbab` | 977/1000 (97.7%) | Accepted | 94:B9:7E:FE:E4:A0 |

The two logs are from different test sessions and should not be treated as a single continuous run or as a statistically validated success rate. The first rejection of `talaa-disjoncteur` confirms that the 0.80 confidence threshold is working correctly.

---

## Build and Flash Instructions

### Prerequisites

- [PlatformIO Core](https://platformio.org/) or PlatformIO IDE extension for VS Code.
- The Edge Impulse export must be placed under `BCResNet-benchmark/lib/BCResNet/`. This folder is not included in the repository because of its size. Export from [Edge Impulse Studio](https://studio.edgeimpulse.com/) project ID 996691 using the **C++ library** option with EON Compiler enabled.

### TinyML Sender

```bash
# Build
platformio run -d BCResNet-benchmark

# Flash
platformio run -d BCResNet-benchmark -t upload

# Serial monitor
platformio device monitor -d BCResNet-benchmark -b 115200
```

Expected startup output:

```
============================================================
  Live Voice Command - VAD Trigger Mode
  BCResNet-v2 | 17 commands | Algerian Darja
  Heltec LoRa32 V2 + INMP441
============================================================
[OK] I2S / INMP441 initialized
[OK] BCResNet-v2 loaded (17 classes, arena=68723 bytes)
[OK] Sample rate: 16000 Hz | Window: 32000 samples
```

### ESP-NOW Receiver

```bash
# Build
platformio run -d BC-ResNet-esp-now-oled

# Flash
platformio run -d BC-ResNet-esp-now-oled -t upload

# Serial monitor
platformio device monitor -d BC-ResNet-esp-now-oled -b 115200
```

### Partition Note

The sender firmware uses `huge_app.csv` because the full build (EON model + TFLM kernels + ESP-NN + OLED driver + ESP-NOW) exceeds the default 1 MB app partition. This is set in `BCResNet-benchmark/platformio.ini`.

### Updating the Model

If a new model is exported from Edge Impulse:

1. Replace the contents of `lib/BCResNet/edge-impulse-sdk/`, `lib/BCResNet/model-parameters/`, and `lib/BCResNet/tflite-model/`.
2. Check the new compiled model filename inside `lib/BCResNet/tflite-model/`.
3. Update the filename in `platformio_edge_impulse.py`:
   ```python
   "+<tflite-model/tflite_learn_996691_5_compiled.cpp>",
   ```
4. Rebuild.

---

## Known Implementation Issues and Fixes

See [`BCResNet-benchmark/IMPLEMENTATION_NOTES.md`](BCResNet-benchmark/IMPLEMENTATION_NOTES.md) for the full list. The main challenges encountered:

| # | Problem | Fix |
|---|---|---|
| 1 | PlatformIO does not auto-compile nested EI/TFLM sources | Custom `platformio_edge_impulse.py` pre-build script |
| 2 | Duplicate linker symbols from EI library auto-detection | `lib_ignore = BCResNet` in `platformio.ini` |
| 3 | Missing `SSD1306Wire.h` | Added ThingPulse OLED dep in `lib_deps` |
| 4 | OLED pin macros undefined on some Heltec variants | `#ifndef` fallbacks for GPIO4/15/16 |
| 5 | `I2S_COMM_FORMAT_I2S` deprecated in ESP-IDF ≥ 4 | ESP-IDF version macro guard |
| 6 | Bluetooth Classic SPP heap conflict with TinyML arena | Removed BT; switched to deferred `espnow_start()`/`espnow_stop()` |
| 7 | ESP-NOW and TinyML RAM conflict | ESP-NOW stack started only after classification, stopped before next window |
| 8 | VAD false triggers from ambient noise | RMS threshold tuned empirically to 150.0; noise class provides a second rejection layer |
| 9 | Silent microphone | INMP441 L/R pin must be tied to GND |

---

## Limitations

This project is a working prototype, not a production system.

- **Validation vs. live accuracy:** 94.8% was measured on the held-out Edge Impulse test set. Live performance depends on microphone distance, room acoustics, speaker variation, and background noise — none of which were formally characterized.
- **Prefix confusion:** Commands sharing verb prefixes (`tafi-`, `eftah-`, `eghlak-`) are more likely to be confused, as shown by the lower per-class F1 scores for `tafi-daw` (0.90) and `eftah-lbab` (0.91).
- **Dataset size:** 100 speakers, 3 repetitions per command. Sufficient for a PFE prototype but small relative to benchmark datasets.
- **No power measurement:** Energy consumption under inference, idle, and transmission was not measured.
- **No formal user study:** System behavior was verified through serial log functional testing. The logs show two accepted commands per session, not a statistically validated success rate.
- **Relay not verified:** GPIO26 is defined in the receiver firmware. Relay operation should only be described as implemented if physically tested.

---

## Project Context and References

This project cites the following key works. The full bibliography is maintained in the thesis document.

| ID | Reference |
|---|---|
| R3 | P. Warden, "Speech Commands", arXiv:1804.03209, 2018 |
| R4 | Y. Zhang et al., "Hello Edge: KWS on Microcontrollers", arXiv:1711.07128, 2018 |
| R5 | B. Kim et al., "Broadcasted Residual Learning for Efficient KWS", INTERSPEECH 2021 |
| R8 | Edge Impulse, "Audio MFCC Documentation" |
| R9 | Edge Impulse, "EON Compiler Documentation" |
| R10 | S. Hymel et al., "Edge Impulse: An MLOps Platform for TinyML", MLSys 2023 |
| R11 | Google AI Edge, "LiteRT for Microcontrollers" |
| R12 | Heltec Automation, "WiFi LoRa 32(V2)" |
| R21 | S. B. Davis and P. Mermelstein, "MFCC", IEEE TASLP, 1980 |
| R22 | Espressif Systems, "ESP-NOW Programming Guide" |

---

## Thesis

The thesis document this project supports follows the structure required by Université Larbi Ben M'Hidi: general introduction, Chapter 1 (theory and state of the art), Chapter 2 (conception and methodology), Chapter 3 (implementation and evaluation), general conclusion, bibliography, and appendices.

`THESIS_WRITING_PROMPTS.md` contains the full chapter-by-chapter writing guide used to produce the thesis text. It is included here as a project artifact, not as a user-facing document.

---

*PFE 2025–2026 — TinyML Keyword Spotting on ESP32*
