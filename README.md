# TinyML Keyword Spotting for Algerian Darja Smart Home Control

![System Architecture Overview](./BC-ResNet%20Train%20code%20and%20live%20mode%20summary/summary/overview.png)

Welcome to the main repository for my  project: **Keyword Spotting for Smart Home Control in Algerian Darja Using TinyML**.

This project implements an end-to-end, offline voice-controlled smart home system using a custom BCResNet neural network running on ESP32 (Heltec WiFi LoRa V2) board. 

## 📂 Project Structure

This repository contains four main components of the system, all working together:

### 1. [Model Training & Pipeline](./BC-ResNet%20Train%20code%20and%20live%20mode%20summary/)
**Folder:** `BC-ResNet Train code and live mode summary/`  
Contains the dataset preparation, MFCC feature extraction, and the BCResNet model training pipeline using Edge Impulse expert mode. The model is trained to recognize 16 distinct Darja smart-home commands plus background noise.

### 2. [Recognition by TinyML ](./BCResNet-benchmark/)
**Folder:** `BCResNet-benchmark/`  
The PlatformIO firmware for the main Heltec WiFi LoRa 32 V2 board. This board captures live audio via an I2S INMP441 microphone, and transmits accepted commands wirelessly via ESP-NOW.

### 3. [Actuator node](./BC-ResNet-esp-now-oled/)
**Folder:** `BC-ResNet-esp-now-oled/`  
The PlatformIO firmware for the receiver node. It listens for valid ESP-NOW command packets, displays the intended action on an OLED screen, triggers local GPIO for the smart home action, and sends an acknowledgment back to the sender.

### 4. [Algerian Darja Dataset](./Al-darjaDataset/)
**Folder:** `Al-darjaDataset/`  
Contains the custom speech dataset collected using Reco for training the keyword spotting model. It includes 4,800 command audio files across 16 classes from 100 speakers, plus a dedicated noise class, formatted as 16 kHz mono WAV files.

> **⭐ If you find this dataset or project useful, please consider giving it a star!**
>
> **📬 Dataset Access:** The Al-Darja KWS dataset is not publicly distributed via a direct download link. To request access, please **contact the author** directly.

## 🚀 System Architecture

1. **User speaks** an Algerian Darja command.
2. **Recognition with TinyML** detects speech, runs the TinyML model, and identifies the command.
3. **Wireless Link (ESP-NOW)** transmits the command quickly to the receiver.
4. **Receiver Node (for smart home action)** executes the command (e.g., turns on a light) and confirms receipt.

 

## 🤝 Open to Collaboration & PhD Opportunities
I am highly passionate about Edge AI, TinyML, EdgeAI and embedded systems. I am actively seeking **PhD opportunities abroad** or research collaborations to further explore efficient machine learning on low-power devices, audio processing, and edge computing. 
If you are interested in my work or have an open PhD position in a related field, please feel free to reach out to me or connect on LinkedIn/GitHub!

For detailed instructions on running or building any specific part of this project, please navigate to the respective folders and read their individual `README.md` files.
> **Working title:** TinyML-Based Algerian Arabic Darija Keyword Spotting for Offline Smart Home Control: Dataset, Model, and Hardware Deployment
> **Email:** tarek.kaid@univ-oeb.dz
