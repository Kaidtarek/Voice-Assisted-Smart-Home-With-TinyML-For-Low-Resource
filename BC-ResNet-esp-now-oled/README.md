# BCResNet ESP-NOW OLED Receiver

This PlatformIO project is the ESP-NOW receiver for the BCResNet TinyML voice-command system. It receives validated command packets from the TinyML sender, displays the command on the onboard OLED, sends an ACK packet back to the sender, and applies a simple output action.

## Hardware

![Receiver log and prototype evidence](../BC-ResNet%20Train%20code%20and%20live%20mode%20summary/summary/IMG_20260620_135403_991.jpg)

**Figure 1. Receiver-side test evidence**

| Part | Value |
|---|---|
| Board | Heltec WiFi LoRa 32 V2 |
| MCU | ESP32 |
| Display | Onboard SSD1306 OLED |
| Wireless link | ESP-NOW |
| Output pin in firmware | GPIO22 |
| Framework | Arduino on PlatformIO |

## Important Files

| File | Purpose |
|---|---|
| `src/main.cpp` | ESP-NOW receiver, packet validation, OLED display, ACK sending |
| `platformio.ini` | Heltec board and OLED library configuration |

## Receiver Flow

```text
Boot
  -> initialize serial
  -> initialize GPIO22 output
  -> initialize OLED
  -> start Wi-Fi station mode
  -> set ESP-NOW channel 1
  -> wait for command packet
  -> validate packet fields
  -> reject invalid packet or unknown command
  -> display accepted label and confidence
  -> apply output action for selected light commands
  -> send ACK packet to sender
```

## Packet Validation

The receiver uses a small application-level validation layer. It checks the packet magic value, protocol version, packet type, shared token, and command label. This is not documented as cryptographic end-to-end security.

| Field | Value |
|---|---|
| ESP-NOW channel | 1 |
| Magic value | `0x4252434E` (`BRCN`) |
| Version | 1 |
| Command type | 1 |
| ACK type | 2 |
| Shared token | `BCRESNET_PFE2026` |
| Packet confidence unit | Permille, 0 to 1000 |

## Accepted Command Labels

| **Label**           | **Category**       | **Translation**                              | **Standard Arabic**   |
| ------------------- | ------------------ | -------------------------------------------- | --------------------- |
| `chaal-dow`         | Lighting           | Turn on the light                            | شغّل الضوء            |
| `tafi-daw`          | Lighting           | Turn off the light                           | أطفئ الضوء            |
| `chaal-clima`       | Climate            | Turn on the air conditioner                  | شغّل المكيّف          |
| `tafi-clima`        | Climate            | Turn off the air conditioner                 | أطفئ المكيّف          |
| `afta7-elma`        | Water supply       | Open the main water supply                   | افتح الماء            |
| `ekfel-elma`        | Water supply       | Close the main water supply                  | اقفل الماء            |
| `eftah-gaz`         | Gas supply         | Open the main gas supply                     | افتح الغاز            |
| `eghlak-gaz`        | Gas supply         | Close the main gas supply                    | أغلق الغاز            |
| `eftah-garage`      | Garage             | Open the garage door                         | افتح المرأب           |
| `eghlak-garage`     | Garage             | Close the garage door                        | أغلق المرأب           |
| `eftah-lbab`        | Door               | Open the door                                | افتح الباب            |
| `eghlak-lbab`       | Door               | Close the door                               | أغلق الباب            |
| `chaal-tv`          | Television         | Turn on the TV                               | شغّل التلفاز          |
| `tafi-tv`           | Television         | Turn off the TV                              | أطفئ التلفاز          |
| `talaa-disjoncteur` | Electricity supply | Raise / switch on the main circuit breaker   | شغّل القاطع الكهربائي |
| `tafi-disjoncteur`  | Electricity supply | Turn off the main circuit breaker            | أطفئ القاطع الكهربائي |
| `noise`             | - - -              | Non-command audio, background noise/speaking | ضوضاء                 |
## Build Result and Runtime Log

The receiver is lighter than the TinyML sender because it does not run the neural network.

| Measurement | Value |
|---|---:|
| PlatformIO RAM used | 43,952 bytes, 13.4% of 327,680 |
| PlatformIO flash used | 768,441 bytes, 23.0% of 3,342,336 |
| Runtime free heap, seq=1 | 254,756 bytes |
| Runtime free heap, seq=2 | 254,716 bytes |
| Accepted packets in log | 2 |
| Rejected packets in log | 0 |

Receiver log summary:

| Sequence | Command | Confidence | Result |
|---:|---|---:|---|
| 1 | `talaa-disjoncteur` | 957/1000 | Accepted, ACK sent |
| 2 | `eftah-lbab` | 977/1000 | Accepted, ACK sent |

## Build and Upload

Install PlatformIO, connect the receiver board, then run after you add `pio` in your Environment Variables. See https://docs.platformio.org/en/latest/envvars.html# :

```bash
pio run
pio run --target upload
pio device monitor -b 115200
```

The sender and receiver must use the same ESP-NOW channel, packet structure, and shared token.

## Notes for Future Work

**Looking Forward:** This project represents a foundational step in offline dialect recognition. I am actively open to collaboration—whether that involves contributing to a wider research initiative, testing on new MCU, or adapting the architecture for related smart-home domains. If you are working in this space, feel free to reach out.

> **Author:** KAID Tarek.
> **supervisor**: Dr. Merazga Ammar
> **Date:** 2026-06-16
> **Working title:** Keyword Spotting for Smart Home Control in  Darja Using TinyML on ESP-MCU based: Dataset, Model Comparison, and End-to-End Deployment