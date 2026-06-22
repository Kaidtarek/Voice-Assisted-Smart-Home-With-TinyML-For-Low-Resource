# BCResNet ESP32 Sender Benchmark

This PlatformIO project runs the trained BCResNet keyword spotting model on a Heltec WiFi LoRa 32 V2 board. The board acts as the TinyML sender: it records audio from an INMP441 microphone, runs Edge Impulse inference locally, shows the result on the OLED, controls a local GPIO action, and sends accepted commands to a receiver using ESP-NOW.

## Hardware

![TinyML sender prototype](../BC-ResNet%20Train%20code%20and%20live%20mode%20summary/summary/IMG_20260620_141317_585.jpg)

**Figure 1. Live prototype test with TinyML sender and smart-home output**

| Part | Value |
|---|---|
| Board | Heltec WiFi LoRa 32 V2 |
| MCU | ESP32, 240 MHz |
| Microphone | INMP441 I2S |
| Display | Onboard SSD1306 OLED |
| Local output | GPIO23 LED/action |
| Wireless link | ESP-NOW |
| Framework | Arduino on PlatformIO |
| Model runtime | Edge Impulse EON compiled TensorFlow Lite Micro |

## INMP441 Wiring

| INMP441 pin | Heltec LoRa32 V2 pin |
|---|---|
| VDD | 3.3V |
| GND | GND |
| SD | GPIO36 |
| SCK | GPIO32 |
| WS | GPIO33 |
| L/R | GND |

The firmware reads the microphone with `I2S_CHANNEL_FMT_ONLY_RIGHT`.

## Important Files

| File or folder | Purpose |
|---|---|
| `src/main.cpp` | Live audio capture, VAD, inference, OLED, GPIO, ESP-NOW sender |
| `platformio.ini` | Heltec board config and build flags |
| `platformio_edge_impulse.py` | Adds the nested Edge Impulse SDK and model sources to the build |
| `IMPLEMENTATION_NOTES.md` | Detailed implementation notes and build explanation |
| `lib/BCResNet/` | Edge Impulse C++ model export |

## Firmware Flow

```text
Boot
  -> initialize OLED
  -> initialize I2S microphone
  -> initialize Edge Impulse classifier
  -> listen in 100 ms chunks
  -> detect speech using RMS VAD
  -> keep 300 ms pre-roll
  -> capture 2 second model window
  -> run run_classifier()
  -> reject noise or confidence below 0.80
  -> show label on OLED
  -> apply GPIO23 action
  -> send accepted command by ESP-NOW
  -> wait for ACK
```

## Model Metadata

| Item | Value |
|---|---:|
| Edge Impulse project ID | 996691 |
| Project name | BCResNet |
| Sample rate | 16000 Hz |
| Raw sample count | 32000 |
| Audio window | 2 seconds |
| Output labels | 17 including `noise` |
| Input type | INT8 |
| Output type | INT8 |
| Tensor arena | 68,723 bytes |

## Live Benchmark Results

The values below come from `summary/sender-log.txt` and the thesis notes.

| Metric | Value |
|---|---:|
| Full sketch size from runtime log | 866.86 KB |
| PlatformIO linker flash used after ESP-NOW integration | 881,013 bytes |
| PlatformIO linker RAM used after ESP-NOW integration | 120,944 bytes |
| Tensor arena | 67.11 KB |
| Audio buffers | 71.88 KB |
| Model time | 809 ms |
| DSP/MFCC time | 294-303 ms |
| Total inference time | 1103-1112 ms |
| Free heap after ESP-NOW stop | 149,892 bytes |
| Largest free block after ESP-NOW stop | 57.99 KB |

## Live Command Log Summary

| Command | Result | Confidence / score | ESP-NOW |
|---|---|---:|---|
| `chaal-dow` | Accepted | 98.8% | ACK received |
| `talaa-disjoncteur` | Rejected first attempt | 0.39 | Not sent |
| `talaa-disjoncteur` | Accepted second attempt | 98.8% | ACK received |

## Build and Upload

Install PlatformIO, connect the Heltec board, then run:

```bash
pio run
pio run --target upload
pio device monitor -b 115200
```

If a new Edge Impulse export is copied into `lib/BCResNet`, check `platformio_edge_impulse.py`. The compiled model filename must match the file inside `lib/BCResNet/tflite-model/`.

## Scope

**Looking Forward:** This project represents a foundational step in offline dialect recognition. I am actively open to collaboration—whether that involves contributing to a wider research initiative, testing on new microcontrollers, or adapting the architecture for related smart-home domains. If you are working in this space, feel free to reach out.

> **Author:** KAID Tarek.
> **supervisor**: Dr. Merazga Ammar
> **Date:** 2026-06-16
> **Working title:** Keyword Spotting for Smart Home Control in  Darja Using TinyML on ESP-MCU based: Dataset, Model Comparison, and End-to-End Deployment