# BCResNet Voice Command Deployment Notes

This file explains the BCResNet deployment project in a practical way: what the project contains, what was changed, the errors that showed up during implementation, and the final successful build result.

## Project Goal

The goal is to deploy the Edge Impulse BCResNet-v2 voice command model on:

- Board: Heltec WiFi LoRa 32 V2
- MCU: ESP32, 240 MHz
- Framework: Arduino through PlatformIO
- Microphone: INMP441 I2S microphone
- Display: onboard SSD1306 OLED
- Model: Edge Impulse BCResNet-v2, int8, EON compiled
- Task: classify 17 Algerian Darja voice commands

The firmware listens to the microphone, waits for speech using a simple VAD RMS threshold, records a full model window, runs Edge Impulse inference, prints the result on serial, shows it on the OLED, and turns GPIO 23 on/off for the light commands.

## Project Structure

Important files and folders:

```text
BCResNet-benchmark/
  platformio.ini
  platformio_edge_impulse.py
  IMPLEMENTATION_NOTES.md
  src/
    main.cpp
  lib/
    BCResNet/
      edge-impulse-sdk/
      model-parameters/
      tflite-model/
        tflite_learn_996691_5_compiled.cpp
        tflite_learn_996691_5_compiled.h
```

The Edge Impulse export is inside `lib/BCResNet`, not directly inside `lib`. That detail matters because PlatformIO does not automatically compile all the required Edge Impulse, TensorFlow Lite Micro, ESP-NN, and ESP-DSP source files from that nested layout.

## Model Information

From `lib/BCResNet/model-parameters/model_metadata.h`:

```text
Project ID: 996691
Project name: BCResNet
Sample rate: 16000 Hz
Raw sample count: 32000
Audio window: 2 seconds
Labels: 17
Input type: int8
Output type: int8
Arena size: 68723 bytes
Inference engine: TensorFlow Lite Micro, EON compiled
```

The firmware uses these model constants directly:

```cpp
static constexpr int SAMPLE_RATE = EI_CLASSIFIER_FREQUENCY;
static constexpr size_t AUDIO_SAMPLES = EI_CLASSIFIER_RAW_SAMPLE_COUNT;
```

That means if the Edge Impulse model window changes later, the firmware follows the exported metadata instead of hardcoding `32000` everywhere.

## Hardware Wiring

INMP441 to Heltec LoRa32 V2:

```text
INMP441 VDD -> 3.3V
INMP441 GND -> GND
INMP441 SD  -> GPIO 36
INMP441 SCK -> GPIO 32
INMP441 WS  -> GPIO 33
INMP441 L/R -> GND
```

The firmware reads the microphone with:

```cpp
I2S_CHANNEL_FMT_ONLY_RIGHT
```

If the microphone is silent or weak, the first thing to check is the INMP441 `L/R` pin and this channel setting.

## What I Implemented

### Step 1: Read the existing project

I inspected:

- `AI_Agent_Prompt.txt`
- `platformio.ini`
- `src/main.cpp`
- `lib/BCResNet/model-parameters/model_metadata.h`
- `lib/BCResNet/model-parameters/model_variables.h`
- `lib/BCResNet/tflite-model/`

The project already had the Edge Impulse export and a first version of `main.cpp`, but `platformio.ini` was still almost empty. Because of that, the model could not reliably build and link as a complete firmware.

### Step 2: Fix PlatformIO configuration

I updated `platformio.ini` with the Heltec board configuration, model build flags, OLED dependency, partition setting, and Edge Impulse build script hook.

Important settings:

```ini
board_build.partitions = huge_app.csv
extra_scripts = pre:platformio_edge_impulse.py

build_flags =
    -DEI_PORTING_ARDUINO=1
    -DEI_PORTING_ESPRESSIF=0
    -DEIDSP_QUANTIZE_FILTERBANK=0
    -DCONFIG_DSP_OPTIMIZED=1
    -DCONFIG_ARDUINO_LOOP_STACK_SIZE=8192
    -DARDUINO_HELTEC_WIFI_LORA_32_V2=1
    -DCORE_DEBUG_LEVEL=0
    -DNDEBUG
    -O2
    -Ilib/BCResNet
    -Ilib/BCResNet/model-parameters

lib_deps =
    ThingPulse/ESP8266 and ESP32 OLED driver for SSD1306 displays

lib_ignore =
    BCResNet
```

Why these settings are needed:

- `extra_scripts` tells PlatformIO to compile the EI/TFLM sources manually.
- `-DEIDSP_QUANTIZE_FILTERBANK=0` avoids duplicate filterbank symbol problems.
- `-DCONFIG_DSP_OPTIMIZED=1` enables ESP-DSP optimized FFT paths.
- `-O2` is better for inference speed than `-Os`.
- `lib_ignore = BCResNet` prevents PlatformIO from treating the whole EI export as a normal library and compiling files twice.
- The OLED dependency provides `SSD1306Wire.h`.

### Step 3: Add the Edge Impulse build script

I added `platformio_edge_impulse.py`.

This script points PlatformIO to the nested EI export:

```python
ei_dir = join(project_dir, "lib", "BCResNet")
```

Then it manually compiles:

- the BCResNet compiled model source
- Edge Impulse Arduino porting code
- EI DSP memory and KissFFT files
- ESP-NN kernels
- ESP-DSP FFT files
- the TensorFlow Lite Micro kernel files needed by the model

The most important model-specific line is:

```python
"+<tflite-model/tflite_learn_996691_5_compiled.cpp>",
```

If a new model is exported later and this filename changes, this line must be updated.

### Step 4: Rewrite the firmware cleanly

I rewrote `src/main.cpp` around the existing behavior, but made it safer and easier to maintain.

Main firmware behavior:

1. Initialize serial.
2. Reset and initialize the Heltec OLED.
3. Initialize the INMP441 I2S microphone.
4. Initialize the Edge Impulse classifier.
5. Listen in 100 ms chunks.
6. Compute RMS for VAD.
7. If RMS is below threshold, stay in listening mode.
8. If RMS crosses threshold, record a full 2 second model window.
9. Run `run_classifier()`.
10. Find the best label.
11. Reject low-confidence predictions or `noise`.
12. Print timing and scores on serial.
13. Show the result on OLED.
14. Apply LED action for `chaal-dow`, `tafi-daw`, or `tafi-dow`.

Important constants:

```cpp
static constexpr size_t VAD_CHUNK = SAMPLE_RATE / 10;
static constexpr int PRE_ROLL_MS = 300;
static constexpr float VAD_THRESHOLD = 150.0f;
static constexpr float NOISE_THRESHOLD = 0.80f;
static constexpr int COMMAND_LED_PIN = 23;
```

The pre-roll buffer keeps 300 ms before speech detection, so the start of a command is not lost when VAD triggers.

### Step 5: Add OLED pin fallbacks

Some Heltec board variants provide these macros automatically:

```cpp
SDA_OLED
SCL_OLED
RST_OLED
```

To avoid compile errors if they are missing, I added fallbacks:

```cpp
#ifndef SDA_OLED
#define SDA_OLED 4
#endif

#ifndef SCL_OLED
#define SCL_OLED 15
#endif

#ifndef RST_OLED
#define RST_OLED 16
#endif
```

### Step 6: Add I2S error handling

The original I2S setup did not check return codes. I changed it to return `true` or `false` and print the ESP error code if initialization fails.

If I2S setup fails, the OLED shows:

```text
I2S init failed
Check INMP441 pins
Serial has error code
```

This makes hardware wiring errors easier to debug.

## Errors Encountered And Fixes

### Error 1: PlatformIO project config was incomplete

Problem:

`platformio.ini` only had:

```ini
platform = espressif32
board = heltec_wifi_lora_32_V2
framework = arduino
```

This was not enough to compile the Edge Impulse export.

Fix:

Added build flags, OLED dependency, `extra_scripts`, partition setting, and `lib_ignore`.

### Error 2: Edge Impulse export was nested under `lib/BCResNet`

Problem:

The previous TC-ResNet project had EI files directly inside `lib/`, but this BCResNet project has them under `lib/BCResNet/`.

Fix:

Created a BCResNet-specific `platformio_edge_impulse.py` using:

```python
ei_dir = join(project_dir, "lib", "BCResNet")
```

### Error 3: PlatformIO does not auto-compile all EI/TFLM sources

Problem:

PlatformIO Library Dependency Finder does not know which EI, TFLM, ESP-NN, and ESP-DSP files are required for this model.

Fix:

Manually listed the required source files in `platformio_edge_impulse.py` and built them with:

```python
env.BuildSources(join("$BUILD_DIR", "edge_impulse"), ei_dir, edge_impulse_sources)
```

### Error 4: Possible multiple definitions from EI library auto-detection

Problem:

If PlatformIO compiles the EI export as a normal library and the custom script also compiles EI sources, linker errors can happen.

Fix:

Added:

```ini
lib_ignore =
    BCResNet
```

The custom script now owns the EI build.

### Error 5: `SSD1306Wire.h` dependency

Problem:

The firmware uses:

```cpp
#include <SSD1306Wire.h>
```

Without the OLED library, this header is missing.

Fix:

Added:

```ini
lib_deps =
    ThingPulse/ESP8266 and ESP32 OLED driver for SSD1306 displays
```

### Error 6: PlatformIO was not on PATH in the shell

Problem:

The `platformio` command was not found directly from the shell.

Fix:

Used the installed executable explicitly:

```powershell
C:\Users\Admin\.platformio\penv\Scripts\platformio.exe
```

### Error 7: Wrong PlatformIO `-d` position

Problem:

This command shape failed:

```powershell
platformio.exe -d PROJECT_PATH run
```

Fix:

Used:

```powershell
platformio.exe run -d PROJECT_PATH
```

### Error 8: Sandbox permission on PlatformIO cache/build folders

Problem:

The first build attempt hit permission errors around:

```text
C:\Users\Admin\.platformio\platforms.lock
C:\Users\Admin\Desktop\pfe2026\TinyML-Models\BCResNet\BCResNet-benchmark\.pio\build
```

Fix:

The build was rerun with elevated permission so PlatformIO could access its package cache and build folders.

### Error 9: I2S communication format warning

Problem:

The first compatibility fallback accidentally used deprecated `I2S_COMM_FORMAT_I2S` even though this ESP32 framework has `I2S_COMM_FORMAT_STAND_I2S`.

Fix:

Added an ESP-IDF-version-aware macro:

```cpp
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(4, 0, 0)
#define I2S_COMM_FORMAT_PHILIPS I2S_COMM_FORMAT_STAND_I2S
#else
#define I2S_COMM_FORMAT_PHILIPS I2S_COMM_FORMAT_I2S
#endif
```

The final build is clean.

## Build Command

From PowerShell:

```powershell
& "C:\Users\Admin\.platformio\penv\Scripts\platformio.exe" run -d "C:\Users\Admin\Desktop\pfe2026\TinyML-Models\BCResNet\BCResNet-benchmark"
```

## Upload Command

With the board connected:

```powershell
& "C:\Users\Admin\.platformio\penv\Scripts\platformio.exe" run -d "C:\Users\Admin\Desktop\pfe2026\TinyML-Models\BCResNet\BCResNet-benchmark" -t upload
```

## Serial Monitor Command

```powershell
& "C:\Users\Admin\.platformio\penv\Scripts\platformio.exe" device monitor -d "C:\Users\Admin\Desktop\pfe2026\TinyML-Models\BCResNet\BCResNet-benchmark" -b 115200
```

Expected serial startup:

```text
============================================================
  Live Voice Command - VAD Trigger Mode
  BCResNet-v2 | 17 commands | Algerian Darja
  Heltec LoRa32 V2 + INMP441
============================================================

[OK] I2S / INMP441 initialized
[OK] BCResNet-v2 loaded (17 classes, arena=68723 bytes)
[OK] Sample rate: 16000 Hz | Window: 32000 samples
[OK] Free heap: XXXXX bytes
```

## Runtime Flow

The model does not run continuously. The firmware uses VAD trigger mode:

1. Read 100 ms of audio.
2. Compute RMS.
3. If RMS is below `150.0`, keep listening.
4. If RMS is above `150.0`, record a full 2 second window.
5. Run Edge Impulse inference.
6. Reject if confidence is below `0.80` or if the label is `noise`.
7. Print all scores and timing.
8. Show result on OLED.
9. Apply LED action if the command is a light command.

Timing printed by firmware:

```text
TOTAL: full run_classifier() time measured by the firmware
DSP/MFCC: Edge Impulse audio feature extraction time
MODEL: Edge Impulse neural network classification time
```

## Updating The Model Later

When exporting a new BCResNet model from Edge Impulse:

1. Replace the generated folders under `lib/BCResNet/`:
   - `edge-impulse-sdk`
   - `model-parameters`
   - `tflite-model`
2. Check the new compiled model filename in `lib/BCResNet/tflite-model/`.
3. Update this line in `platformio_edge_impulse.py`:

```python
"+<tflite-model/tflite_learn_996691_5_compiled.cpp>",
```

4. Check `EI_CLASSIFIER_RAW_SAMPLE_COUNT` and `EI_CLASSIFIER_FREQUENCY`.
5. Build again.
6. Upload and test serial output.

## Final Success Model Step

The final build command was:

```powershell
& "C:\Users\Admin\.platformio\penv\Scripts\platformio.exe" run -d "C:\Users\Admin\Desktop\pfe2026\TinyML-Models\BCResNet\BCResNet-benchmark"
```

Final result:

```text
SUCCESS
RAM:   33.2% used, 108868 bytes from 327680 bytes
Flash: 14.3% used, 448821 bytes from 3145728 bytes
Firmware: .pio\build\heltec_wifi_lora_32_V2\firmware.bin
```

This means the BCResNet model, Edge Impulse runtime, TFLM kernels, ESP-NN, ESP-DSP, microphone code, OLED code, and command logic all compile together successfully for the Heltec WiFi LoRa 32 V2.
