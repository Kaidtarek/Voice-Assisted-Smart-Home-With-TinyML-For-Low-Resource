# BCResNet Training and Live Mode Summary

This folder documents the training side of the project. The goal is to build a compact keyword spotting model for Algerian Darja smart-home commands, then export it for ESP32 deployment with Edge Impulse and TensorFlow Lite Micro.

The model is a BCResNet inspired Keras model trained in Edge Impulse expert mode. It uses MFCC features and is exported as an INT8 / EON compiled model for microcontroller inference.

## Project Pipeline

```text
Command vocabulary
  -> WAV dataset preparation
  -> MFCC feature extraction
  -> BCResNet training
  -> INT8 / EON export
  -> PlatformIO firmware integration
  -> Live I2S microphone inference
  -> OLED, GPIO, and ESP-NOW output
```

## Main Files

| File or folder | Purpose |
|---|---|
| `train-script.py` | Edge Impulse expert-mode Keras training code |
| `summary/` | Screenshots, logs, and prototype photos used in the thesis |
| `THESIS_WRITING_PROMPTS.md` | Strict thesis facts and writing rules |
| `summary/sender-log.txt` | Sender live inference and ESP-NOW ACK log |
| `summary/receiver-logtxt` | Receiver ESP-NOW command log |

## Edge Impulse Setup

![Edge Impulse impulse design](summary/Impulse.png)

**Figure 1. Edge Impulse impulse design with time-series audio, MFCC, and classification blocks**

| Parameter | Value |
|---|---:|
| Sample rate | 16 kHz |
| Model window | 2 seconds |
| Feature type | MFCC |
| MFCC coefficients | 13 |
| Frame length | 20 ms |
| Frame stride | 10 ms |
| Filter count | 32 |
| FFT length | 512 |
| Low frequency | 0 Hz |
| High frequency | 8000 Hz |
| Pre-emphasis | 0.98 |
| Normalization window | 101 |

## Model Architecture

The training script defines a 1D BCResNet-v2 inspired classifier:

| Block | Details |
|---|---|
| Input | Flattened MFCC feature vector |
| Reshape | Frames x 13 MFCC coefficients |
| Stem | `Conv1D(24, kernel_size=1)`, batch normalization, ReLU |
| Main blocks | 6 broadcast/residual-inspired Conv1D blocks |
| Dilation rates | 1, 2, 4, 8, 1, 2 |
| Pooling | Global average pooling |
| Regularization | Dropout 0.4 |
| Output | Softmax over command classes |

## Training Configuration

| Item | Value |
|---|---:|
| Epoch limit | 120 |
| Optimizer | Adam |
| Learning rate | 0.001 |
| Loss | Categorical cross-entropy |
| Label smoothing | 0.05 |
| Batch size | 32 |
| Early stopping | Validation accuracy, patience 20 |
| LR scheduler | ReduceLROnPlateau, patience 7, factor 0.5 |

## Training and Validation Results

![Training graph](summary/training%20graph.png)

**Figure 2. Training and validation accuracy/loss curves**

| Metric | Value |
|---|---:|
| Validation accuracy | 94.8% |
| Validation loss | 0.25 |
| Weighted precision | 0.95 |
| Weighted recall | 0.95 |
| Weighted F1 score | 0.95 |
| ROC AUC | 1.00 |

## Deployment Estimates

![On-device performance](summary/Data%20explorer%20+%20on-device%20performance.png)

**Figure 3. Edge Impulse data explorer and estimated on-device performance**

| Edge Impulse estimate | Value |
|---|---:|
| Inferencing time | 374 ms |
| Peak RAM | 58.8 KB |
| Flash usage | 79.3 KB |
| TFLite float32 model | 134 KB |
| TFLite int8 model | 68 KB |
| Keras H5 model | 120 KB |

## Live Prototype Evidence

The live sender log reports accepted commands and one low-confidence rejection before a valid command was accepted.

| Evidence | Value |
|---|---|
| Accepted sender command | `chaal-dow`, 98.8% |
| Rejected sender attempt | `talaa-disjoncteur`, score 0.39 below 0.80 threshold |
| Accepted sender command | `talaa-disjoncteur`, 98.8% |
| ESP-NOW result | ACK confirmed for accepted commands |
| Runtime total inference | 1103-1112 ms per command |
| Runtime DSP/MFCC time | 294-303 ms |
| Runtime model time | 809 ms |

**Looking Forward:** This project represents a foundational step in offline dialect recognition. I am actively open to collaboration—whether that involves contributing to a wider research initiative, testing on new microcontrollers, or adapting the architecture for related smart-home domains. If you are working in this space, feel free to reach out.

> **Author:** KAID Tarek.
> **supervisor**: Dr. Merazga Ammar
> **Date:** 2026-06-16
> **Working title:** Keyword Spotting for Smart Home Control in  Darja Using TinyML on ESP-MCU based: Dataset, Model Comparison, and End-to-End Deployment