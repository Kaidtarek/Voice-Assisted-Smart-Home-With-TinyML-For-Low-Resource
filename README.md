# TinyML Keyword Spotting for Algerian Darja Smart Home Control

![System Architecture Overview](./BC-ResNet%20Train%20code%20and%20live%20mode%20summary/summary/overview.png)

Welcome to the main repository for my  project: **Keyword Spotting for Smart Home Control in Algerian Darja Using TinyML**.

This project implements an end-to-end, offline voice-controlled smart home system using a custom BCResNet neural network running on ESP32 (Heltec WiFi LoRa V2) board. 

## Results

Dataset: 4,800 recordings from 100 speakers, 16 compound commands plus 300 noise recordings, 17 classes in total. A paper describing this work is under review at IAJIT (manuscript IAJIT-2026-08-875, revision 1 submitted 3 December 2026).

| Model | Validation accuracy | Notes |
|---|---|---|
| BC-ResNet | 94.8% | Weighted F1 0.95. Deployed model, see below. |
| TC-ResNet | 94.10% | Baseline. Code: [TC-ResNet repository](https://github.com/Kaidtarek/Voice-Assisted-TC-ResNet-model-with-benchmark-) |
| DS-CNN | 74.71% | Baseline. Code: [DS-CNN repository](https://github.com/Kaidtarek/Voice-Assisted-DS-CNN-model-with-benchmark) |

Deployment: BC-ResNet quantised to INT8 and running on an ESP32 (Heltec LoRa32) with 67 KB working memory. Inference takes 810 ms; feature extraction plus recognition takes about 1.1 s; time to ESP-NOW acknowledgment is 1.47 s.

One finding from the error analysis: commands sharing the same verb prefix are confused 2.2 to 5.7 times more often than other command pairs (prefix-bias effect).

## Demo



https://github.com/user-attachments/assets/82367f4f-de34-4750-afce-7735ad6bf533



Watch the demo video: [docs/demo.mp4](docs/demo.mp4)

## Related repositories

- DS-CNN baseline: https://github.com/Kaidtarek/Voice-Assisted-DS-CNN-model-with-benchmark
- TC-ResNet baseline: https://github.com/Kaidtarek/Voice-Assisted-TC-ResNet-model-with-benchmark-
- This repository: BC-ResNet model and ESP32 deployment

## Citation

If you use this work, please cite the paper once published. Manuscript: "TinyML-based Algerian Arabic Darija keyword spotting for offline smart home control: Dataset, model, and hardware deployment", IAJIT, under review (manuscript IAJIT-2026-08-875).

Authors: Merazga Ammar, Kaid Tarek, Moulahcene Fateh, Khalef Rostom, Mellal Naçima.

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


## License

This project is licensed under the PolyForm Noncommercial License 1.0.0. See the LICENSE file for the full terms. Noncommercial use, including academic research and developing this project, is free. For commercial use, contact tarek.kaid@univ-oeb.dz for a commercial license.
