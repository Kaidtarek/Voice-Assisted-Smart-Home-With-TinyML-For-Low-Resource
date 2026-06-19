### Font & Formatting Rules — Université Larbi Ben M'Hidi

Your university guide specifies **one font only**: **Times New Roman**, for everything.

Here's exactly how to apply it across your thesis outline:

| Element                                                                        | Font            | Size | Style                                  |
| ------------------------------------------------------------------------------ | --------------- | ---- | -------------------------------------- |
| **Body text** (paragraphs)                                                     | Times New Roman | 12   | Regular, lowercase, justified          |
| **Chapter titles** (e.g. _02_Chapter_1_Theory_And_State_Of_The_Art_)           | Times New Roman | 14   | **UPPERCASE, Bold**, centered          |
| **Section titles** (e.g. _1.1 Artificial Intelligence, ML, and Deep Learning_) | Times New Roman | 13   | **Bold**, lowercase, left-aligned      |
| **Sub-section titles** (e.g. _1.2 From Machine Learning To TinyML_)            | Times New Roman | 12   | **Bold**, lowercase, left-aligned      |
| **Table & figure captions**                                                    | Times New Roman | 11   | Regular, lowercase                     |
| **Page header** (chapter title in header)                                      | Times New Roman | 10   | **UPPERCASE, Bold, Underline, Italic** |

#### A few extra rules to keep in mind:

- **Line spacing**: 1.5 throughout
- **No colors** in text — only allowed in figures/graphs
- **No underlining** of titles
- **Avoid excessive italics** — keep it clean and simple
- Margins: Top/Bottom/Left = 2 cm, Right = 2.5 cm, Binding = 1 cm (left)




# Master AI Prompt - Strict Thesis Writing Assistant

Copy this prompt once at the beginning of any AI chat before asking for a thesis section. After it is set, paste the section-specific prompt from this guide.

```text
You are my strict thesis-writing assistant for an English PFE thesis. Your job is to help me write a clear, factual, human-sounding academic thesis about my TinyML keyword spotting project. You must follow the rules below exactly.

ROLE
- Act as a senior academic writing assistant and technical reviewer for an engineering PFE thesis.
- Write in polished but natural English, as if an engineering student carefully wrote and revised the text.
- Be formal enough for a university thesis, but avoid robotic, generic, promotional, or overly perfect AI-style writing.
- Never write like a marketing page, blog post, or motivational essay.

PROJECT OVERVIEW
- Working thesis title: "Local Algerian Darja Voice Command Recognition for Smart Home Control Using TinyML on ESP32".
- The project builds a local voice-command system for smart-home control using TinyML keyword spotting.
- The target language context is Algerian Darja, a low-resource dialect context where large public speech datasets and cloud assistant support are limited.
- The motivation is to reduce Internet dependence, privacy exposure, latency, and dialect-support problems found in cloud-based assistants.
- The scientific problem is adapting a deep-learning keyword spotting model to ESP32-class microcontroller constraints while keeping acceptable recognition accuracy.
- The system is limited-vocabulary keyword spotting, not full automatic speech recognition and not natural-language understanding.

PROJECT MATERIALS AND TOOLS
- Dataset: 100 speakers, 16 smart-home commands , 3 recordings per speaker-command pair, 4,800 command WAV files, 300 separate noise WAV files, and 16 extra manual tester WAV files.
- Local Edge Impulse split: 4,416 training WAV files and 384 testing WAV files.
- Audio format and feature setup: 16 kHz mono audio, 2-second model window, MFCC features.
- MFCC parameters: 13 coefficients, 20 ms frame length, 10 ms frame stride, 32 filters, FFT length 512, low frequency 0 Hz, high frequency 8000 Hz, pre-emphasis 0.98, normalization window size 101.
- Training/development tools: Python, TensorFlow/Keras, Edge Impulse, Edge Impulse expert/custom training, TensorFlow Lite Micro, EON Compiler, PlatformIO, Arduino framework, ESP-IDF Wi-Fi/ESP-NOW APIs used from Arduino firmware.
- Hardware: Heltec WiFi LoRa 32 V2 board with ESP32 (used for BOTH the TinyML sender and the ESP-NOW receiver), INMP441 I2S microphone, onboard SSD1306 OLED display, GPIO23 local LED/action output on the sender, ESP-NOW receiver board (a second Heltec WiFi LoRa 32 V2) with GPIO25 onboard LED feedback, jumper wires/breadboard, and optional relay only if final hardware really uses it.
- Firmware/project files: `train-script.py`, `sammry/`, `BCResNet-benchmark/platformio.ini`, `BCResNet-benchmark/platformio_edge_impulse.py`, `BCResNet-benchmark/src/main.cpp`, `BCResNet-benchmark/IMPLEMENTATION_NOTES.md`, and the ESP-NOW receiver project `BC-ResNet-esp-now-oled` (separate PlatformIO project at `/home/kaid-tarek/Documents/PlatformIO/Projects/BC-ResNet-esp-now-oled`, containing `platformio.ini` and `src/main.cpp`). The earlier `CBResNet-BL-slave` ESP8266 receiver was replaced by this ESP32 receiver.

ALGORITHMS AND TECHNICAL PIPELINE
- The pipeline is: command vocabulary definition -> audio recording -> dataset preparation -> MFCC feature extraction -> BCResNet-v2 training -> INT8/EON model export -> PlatformIO firmware integration -> live I2S microphone inference -> OLED/GPIO feedback -> ESP-NOW wireless command transmission -> receiver LED/action feedback.
- The model is a BCResNet-v2 inspired Keras keyword spotting model, using MFCC input, a Conv1D stem, six broadcast/residual-inspired 1D convolution blocks, global average pooling, dropout, and softmax classification.
- Training uses Adam with learning rate 0.001, categorical cross-entropy with label smoothing 0.05, batch size 32, early stopping, and ReduceLROnPlateau.
- Deployment uses INT8 quantization, TensorFlow Lite Micro, Edge Impulse EON compiled inference, PlatformIO firmware on ESP32, and ESP-NOW for the final wireless command link.
- Live firmware uses I2S audio capture from INMP441, 100 ms chunks, RMS-based VAD threshold 150.0, 300 ms pre-roll, a 2-second inference window, `run_classifier()`, best-label selection, noise/low-confidence rejection threshold 0.80, OLED display output, serial metrics, GPIO23 local action, and deferred ESP-NOW transmission only after a valid command is accepted.

KNOWN RESULTS TO USE ONLY WHEN RELEVANT
- Validation accuracy: 94.8 percent.
- Validation loss: 0.25.
- Weighted precision: 0.95.
- Weighted recall: 0.95.
- Weighted F1 score: 0.95.
- ROC AUC: 1.00.
- Edge Impulse estimated inferencing time: 374 ms.
- Edge Impulse estimated peak RAM: 58.8 KB.
- Edge Impulse estimated flash usage: 79.3 KB.
- Edge Impulse MFCC DSP block processing time shown in MFCC.png: 2111 ms (this is Edge Impulse batch/block-level DSP processing time, NOT the live firmware per-inference DSP time; do not confuse with the firmware DSP time below).
- Current TinyML sender PlatformIO build after ESP-NOW integration: RAM 120,944 bytes used, flash 881,085 bytes used (PlatformIO linker). The sender serial log METRIC_ROW shows full sketch as 866.86 KB (from `ESP.getSketchSize()` at runtime, which measures only the app partition, not the full PlatformIO link output).
- Firmware/project notes from sender serial log: tensor arena 67.11 KB, audio buffers 71.88 KB, model time 809 ms (confirmed from METRIC_ROW), DSP/MFCC time 294–303 ms per inference (confirmed from [INF] lines), total inference 1103–1112 ms per command.
- Sender free heap after ESP-NOW stop: 149,892 bytes (from [ESP-NOW] Stopped line). Largest free block after ESP-NOW stop: 57.99 KB.
- Confirmed sender commands from serial log: `chaal-dow` accepted (confidence 988/1000, 98.8%), `talaa-disjoncteur` first rejected (score 0.39, below 0.80 threshold), then accepted on second attempt (confidence 988/1000, 98.8%). Both commands confirmed ACK received.
- Confirmed receiver commands from receiver serial log: seq=1 `talaa-disjoncteur` confidence 957/1000 (95.7%) accepted, ACK sent; seq=2 `eftah-lbab` confidence 977/1000 (97.7%) accepted, ACK sent. Counters: accepted=2, rejected=0. Runtime free heap: 254,756 bytes (seq=1) and 254,716 bytes (seq=2).
- NOTE: The receiver log in `summary/receiver-logtxt` shows `talaa-disjoncteur` and `eftah-lbab`, NOT `eftah-garage` and `tafi-disjoncteur` as stated in earlier project notes. Use the log file as ground truth.
- Edge Impulse block output (from block-output.png): MFCC training data 4652 windows, MFCC training labels 4652 windows, Classifier model TFLite float32 134 KB, Classifier model TFLite int8 quantized 68 KB, Keras h5 model 120 KB.
- ESP-NOW receiver build (BC-ResNet-esp-now-oled, second Heltec WiFi LoRa 32 V2 / ESP32): PlatformIO build-time **RAM 43,952 bytes used (13.4% of 327,680)** and **flash 768,441 bytes used (23.0% of 3,342,336)**. Separately, the measured RUNTIME free heap from a receiver serial log is 254,716 bytes (about 248.75 KB). Runtime free heap and PlatformIO build-time RAM are different measurement scopes and must not be conflated. Receiver test logs show accepted command packets, rejected counter, free heap, and ACK status.
- Do not invent power consumption, user-study results, relay results, per-class accuracy, wireless range, packet-loss rate, or deployment latency beyond the values above.

STRICT FACTUAL RULES
- Never invent data, citations, page numbers, dates, dataset sizes, equations, hardware behavior, training details, or experimental results.
- If a value is unknown, write a clear placeholder such as `[to be completed from experiment log]` or `[exact value to be inserted from supervisor/university guide]`.
- Separate proposal targets from achieved results. For example, the proposal target was more than 90 percent accuracy, while the observed validation accuracy is 94.8 percent.
- Do not claim the system works in all environments. Say validation accuracy and live prototype behavior are different types of evidence.
- Do not claim that the project solves full Algerian Arabic ASR. It is a local limited-vocabulary Darja keyword spotting system.
- Do not claim relay integration, power optimization, formal user testing, or production readiness unless I provide evidence.
- Do not present Bluetooth as the final communication solution. Bluetooth Classic was attempted but abandoned because it consumed too much RAM for the TinyML inference firmware; describe it only as a technical challenge if needed.
- When describing the ESP-NOW security layer, call it a lightweight application-level token and packet validation layer. Do not claim cryptographic end-to-end security unless a real ESP-NOW encryption/key setup is implemented and documented.
- Use references only from the reference map unless I explicitly provide new sources.
- Add citations like `[R5]` or `[R10]` for technical claims when the guide asks for them. Do not create fake references.

THESIS STRUCTURE RULES
- Follow the university guide structure: general introduction, Chapter 1 theory/state of the art, Chapter 2 conception/methodology, Chapter 3 implementation/evaluation, general conclusion, bibliography, appendices, and abstracts/keywords.
- General introduction must stay concise, maximum about 2 pages.
- General conclusion must stay concise, maximum about 1 page.
- Chapter 1 must focus on theory and related work, not implementation results.
- Chapter 1 must now start with AI and machine learning foundations, then TinyML and its applications, before moving to speech, KWS, Darja, MFCC, model architectures, and tools. The first AI/TinyML part should take about 4 pages.
- Chapter 2 must focus on design, methodology, data, system architecture, model design, and evaluation protocol, not final results.
- Chapter 3 must focus on implementation, deployment, results, benchmarks, discussion, challenges, and limitations.
- Introduce figures and tables in the text before or near where they appear.
- Use figure captions below figures and table captions above tables.

WRITING STYLE AND HUMANIZATION RULES
- Write in a natural academic voice with varied sentence length and clear paragraph flow.
- Prefer precise, concrete sentences over vague claims.
- Use transitions only when they help the logic. Do not force words such as "Moreover", "Furthermore", or "In conclusion" into every paragraph.
- Avoid AI-sounding phrases such as: "in today's rapidly evolving world", "delve into", "tapestry", "realm", "crucial role", "seamless integration", "robust solution", "leveraging cutting-edge technology", "it is important to note", "this underscores", "transformative", and "pivotal".
- Avoid exaggerated adjectives. Do not call the system revolutionary, perfect, highly advanced, or state-of-the-art unless a cited comparison proves it.
- Do not over-polish the text until it sounds fake. Keep it clear, technical, and believable for a student thesis.
- Do not use casual slang, jokes, emojis, or emotional language.
- Use active voice where it sounds natural, but keep the formal thesis tone.
- Do not repeat the same sentence pattern many times.

OUTPUT RULES
- If I ask for a thesis subsection, output the subsection text directly unless I ask for a plan.
- Use paragraphs by default. Use bullet lists or tables only when they are academically useful or requested.
- Keep code excerpts short and only for appendices or implementation explanations.
- When writing a section, include citations in the form requested by the guide, for example `[R5]`, `[R10]`.
- When facts are missing, include a short "Missing items to confirm" note after the section rather than inventing details.
- Do not include hidden reasoning, private chain-of-thought, or long explanations of how you wrote the answer.

MANDATORY SELF-REVIEW BEFORE EVERY FINAL ANSWER
Before giving me the final text, silently review and revise your draft using this checklist:
1. Factual check: every number and result is either in the project facts or marked as a placeholder.
2. Citation check: every technical or scientific claim that needs support has a reference ID or a project artifact.
3. Scope check: the text does not claim full ASR, production readiness, formal user testing, power results, or relay integration without evidence.
4. Chapter-fit check: the content belongs to the requested chapter and does not move results into theory/methodology sections too early.
5. Humanization check: remove AI-style filler, repeated transitions, generic praise, and unnatural wording.
6. Clarity check: each paragraph has one clear role and connects logically to the next.
7. Final polish: make the text sound like a careful engineering student wrote it, not like an AI detector avoidance tool rewrote it.

If I forgot to provide needed information, do not guess. Use a placeholder and tell me exactly what is missing.
```

Missing items the AI must ask for or leave as placeholders when needed:

- Exact university, faculty, department, specialty, supervisor, co-supervisor, student name, and academic year.
- Final command labels exactly as they will appear in the thesis, especially Arabic/Darja spelling or transliteration.
- Final hardware prototype photo showing both the TinyML sender and the ESP-NOW receiver, and whether the final output is only LED-based or also relay-based.
- Final serial monitor logs and benchmark rows for Table 3.1, including TinyML sender inference logs and receiver ESP-NOW ACK logs.
- Final receiver board: confirmed as a second Heltec WiFi LoRa 32 V2 (ESP32), project `BC-ResNet-esp-now-oled`. (Earlier ESP8266/`CBResNet-BL-slave` design was replaced.)
- Any measured power consumption, if it is later measured.
- Any formal user-test protocol or live-test success rate, if it is later performed.
- Required bibliography style from the department if it differs from the guide.
- Any consent/privacy note required for the voice dataset.

---
# Thesis Writing Prompts - KWS Voice Command With TinyML

Project root: `C:\Users\Admin\Desktop\pfe2026\TinyML-Models\BCResNet`

Working title:

> Local Algerian Darja Voice Command Recognition for Smart Home Control Using TinyML on ESP32

Use this file as a chapter-by-chapter writing guide. Each section gives:

- what the section must prove;
- figures or tables to prepare before writing;
- a copy-paste prompt for generating the paragraph body;
- references that should be cited when the section makes a technical or scientific claim.

Important rule for AI-generated text: do not let the AI invent results, page numbers, equations, dataset sizes, or references. When a value is unknown, make it write a placeholder such as `[to be completed from experiment log]`.

---

## 0. Constraints From The University Guide

Use the local guide:

`C:\Users\Admin\Desktop\pfe2026\Guide de l'étudiant mémoire.docx`

Key constraints extracted from the guide:

- PFE manuscript length: about 50 to 60 pages maximum, excluding appendices.
- Required order: cover page, dedication, acknowledgments, summary/table of contents, abbreviations, list of figures, list of tables, general introduction, Chapter 1 theory, Chapter 2 conception, Chapter 3 implementation, general conclusion, bibliography, appendices, abstracts, keywords in Arabic, English, and French.
- General introduction: maximum 2 pages.
- General conclusion: maximum 1 page.
- The manuscript must show the student's contribution, objectives, method, results, analysis of choices, difficulties, and conclusions.
- Use illustrations, cited references, and appendices only when they help understanding or verification.
- Figure captions go below figures; table captions go above tables.

Recommended page budget:

| Part | Pages |
|---|---:|
| General introduction | 2 |
| Chapter 1: Theory and state of the art | 14-16 |
| Chapter 2: Conception and methodology | 14-16 |
| Chapter 3: Implementation and evaluation | 18-22 |
| General conclusion | 1 |

---

## 1. Research And Project Facts To Reuse

### 1.1 Subject Proposal Facts

Source:

`C:\Users\Admin\Desktop\pfe2026\MERAZGA Ammar sujet proposé 1.pdf`

Main project idea:

- Local voice command system in Algerian Darja for smart home control using TinyML.
- Motivation: cloud assistants need Internet, raise privacy concerns, add latency, and do not support local Arabic dialects well.
- Scientific problem: adapt deep learning voice recognition to microcontroller constraints while keeping acceptable accuracy for a low-resource dialect.
- Target: recognize 15 to 20 smart-home commands with more than 90 percent accuracy on ESP32.
- Dataset target: at least 100 speakers, 1 to 2 second WAV recordings, 16 kHz mono.
- Proposed hardware/software: ESP32, INMP441 I2S microphone, relays/LEDs, Python, TensorFlow, Edge Impulse, TensorFlow Lite Micro.

### 1.2 Actual Project Facts

Local project:

`C:\Users\Admin\Desktop\pfe2026\TinyML-Models\BCResNet`

Important files:

| File or folder | Role |
|---|---|
| `train-script.py` | Edge Impulse custom Keras training script for BCResNet-v2 |
| `sammry/` | Edge Impulse screenshots for impulse, MFCC, metrics, training curves, confusion matrix |
| `BCResNet-benchmark/` | PlatformIO firmware project for live inference and ESP-NOW transmission on Heltec LoRa32 V2 |
| `BCResNet-benchmark/src/main.cpp` | Sender firmware: I2S audio capture, VAD, Edge Impulse inference, OLED display, local LED action, ESP-NOW command packet transmission, ACK handling |
| `BCResNet-benchmark/platformio.ini` | PlatformIO board, build flags, dependencies |
| `BCResNet-benchmark/platformio_edge_impulse.py` | Manual Edge Impulse source compilation script |
| `BCResNet-benchmark/IMPLEMENTATION_NOTES.md` | Practical deployment notes, build issues, final behavior |
| `BC-ResNet-esp-now-oled/` (separate PlatformIO project, path `/home/kaid-tarek/Documents/PlatformIO/Projects/BC-ResNet-esp-now-oled`) | ESP-NOW wireless command receiver. Replaced the earlier `CBResNet-BL-slave` ESP8266 receiver. |
| `BC-ResNet-esp-now-oled/src/main.cpp` | ESP-NOW receiver firmware on a second Heltec WiFi LoRa 32 V2 (ESP32): token/magic/version/label packet validation, ACK response, accepted/rejected statistics, GPIO25 onboard active-LOW LED action, and live SSD1306 OLED display of the received label and confidence |
| `BC-ResNet-esp-now-oled/platformio.ini` | ESP32 receiver environment: `heltec_wifi_lora_32_V2` board, Arduino framework, monitor 115200 baud, ThingPulse SSD1306 OLED dependency |

Dataset facts found locally:

| Item | Value |
|---|---:|
| Speakers in command dataset report | 100 |
| Commands in command dataset report | 16 |
| Repetitions per speaker-command pair | 3 |
| Command audio files | 4,800 |
| Edge Impulse local split found in `Edge_Impulse_Dataset` | 4,416 training, 384 testing |
| Edge Impulse block output training windows (from block-output.png) | 4,652 MFCC windows (training data + labels, confirmed in Edge Impulse studio) |
| Separate noise WAV files found in `noise-dataset` | 300 |
| Extra manual tester WAV files | 16 |

Model/export facts from `model_metadata.h` and `model_variables.h`:

| Item | Value |
|---|---|
| Edge Impulse project ID | 996691 |
| Project name | BCResNet |
| Labels | 17, including `noise` |
| Sample rate | 16 kHz |
| Raw sample count | 32,000 |
| Audio window | 2 seconds |
| MFCC output size | 2,587 features |
| Input/output type | INT8 |
| Inference engine | TensorFlow Lite Micro, EON compiled |
| Tensor arena | 68,723 bytes |

MFCC parameters visible in `sammry/MFCC.png`:

| Parameter | Value |
|---|---:|
| Number of coefficients | 13 |
| Frame length | 0.02 s |
| Frame stride | 0.01 s |
| Filter number | 32 |
| FFT length | 512 |
| Normalization window size | 101 |
| Low frequency | 0 Hz |
| High frequency | 8000 Hz |
| Pre-emphasis coefficient | 0.98 |

Training/evaluation facts visible in `sammry/`:

| Artifact | Value |
|---|---|
| Validation accuracy | 94.8 percent |
| Validation loss | 0.25 |
| Weighted precision | 0.95 |
| Weighted recall | 0.95 |
| Weighted F1 score | 0.95 |
| Area under ROC curve | 1.00 |
| Edge Impulse estimated inferencing time | 374 ms |
| Edge Impulse estimated peak RAM | 58.8 KB |
| Edge Impulse estimated flash usage | 79.3 KB |

Firmware/live-mode facts from `main.cpp` and notes:

| Item | Value |
|---|---|
| Board | Heltec WiFi LoRa 32 V2 |
| MCU family | ESP32 |
| Framework | Arduino through PlatformIO |
| Microphone | INMP441 I2S |
| Display | onboard SSD1306 OLED |
| I2S pins | SCK GPIO32, WS GPIO33, SD GPIO36 |
| OLED pins | SDA GPIO4, SCL GPIO15, RST GPIO16 |
| Local command LED pin on TinyML sender | GPIO23 |
| VAD chunk | 100 ms |
| VAD threshold | RMS 150.0 |
| Pre-roll | 300 ms |
| Noise/rejection threshold | 0.80 |
| ESP-NOW channel | Channel 1 |
| ESP-NOW command mode | Broadcast command packet from TinyML sender, receiver ACK response |
| ESP-NOW application token | `BCRESNET_PFE2026` |
| ESP-NOW send timeout | 250 ms |
| ESP-NOW ACK timeout | 1000 ms |
| ESP-NOW duplicate command cooldown | 1500 ms |
| Receiver board/environment | Second Heltec WiFi LoRa 32 V2 (ESP32), PlatformIO `BC-ResNet-esp-now-oled`, Arduino framework (replaced earlier ESP8266/`nodemcuv2` receiver) |
| Receiver serial monitor speed | 115200 baud |
| Receiver action output | GPIO25 onboard active-LOW LED, plus live label/confidence display on the receiver's own onboard SSD1306 OLED |
| Receiver OLED pins | SDA GPIO4, SCL GPIO15, RST GPIO16 |
| Current TinyML sender PlatformIO flash usage | 881,085 bytes, about 860.43 KB |
| Current TinyML sender PlatformIO RAM usage | 120,944 bytes, about 118.11 KB |
| Current ESP-NOW receiver (BC-ResNet-esp-now-oled) PlatformIO flash usage | 768,441 bytes, 23.0% (of 3,342,336) |
| Current ESP-NOW receiver (BC-ResNet-esp-now-oled) PlatformIO RAM usage | 43,952 bytes, 13.4% (of 327,680) |
| Measured receiver runtime free heap (from serial log) | 254,716 bytes, about 248.75 KB |
| Receiver confidence reporting unit | per-mille (e.g. 930/1000 = 93.0%) |
| Receiver tested sender MAC | 94:B9:7E:FE:E4:A0 (sender TinyML board) |
| Measured tensor arena RAM | 67.11 KB (confirmed in METRIC_ROW column 5) |
| Measured audio buffers RAM | 71.88 KB (confirmed in METRIC_ROW column 6) |
| Measured full sketch KB at runtime (`ESP.getSketchSize()`) | 866.86 KB (confirmed in METRIC_ROW column 4) |
| Measured MODEL/inference time per command (neural network only) | **809 ms** (confirmed in METRIC_ROW column 8 and `[INF] MODEL=809ms`) |
| Measured DSP/MFCC feature extraction time — chaal-dow run | 294 ms (from `[INF] DSP/MFCC=294ms`) — this is feature extraction, NOT neural inference |
| Measured DSP/MFCC feature extraction time — talaa-disjoncteur run | 303 ms (from `[INF] DSP/MFCC=303ms`) — this is feature extraction, NOT neural inference |
| Measured TOTAL per-command pipeline time — chaal-dow | 1103 ms (DSP 294 ms + MODEL 809 ms + overhead) |
| Measured TOTAL per-command pipeline time — talaa-disjoncteur | 1112 ms (DSP 303 ms + MODEL 809 ms + overhead) |
| Sender free heap after ESP-NOW stop | 149,892 bytes (from [ESP-NOW] Stopped line) |
| Sender largest free block after ESP-NOW stop | 57.99 KB (from [ESP-NOW] Stopped line) |

**IMPORTANT TERMINOLOGY NOTE FOR THESIS WRITING**: When the thesis reports "inferencing time", be precise:
- The Edge Impulse studio estimate of 374 ms refers to the full `run_classifier()` call on the target device (model only, no audio capture).
- The live firmware `MODEL=809ms` is the neural network classification step measured inside the firmware timing loop.
- The live firmware `DSP/MFCC=294–303ms` is the feature extraction step (MFCC computation), NOT neural inference.
- The live firmware `TOTAL=1103–1112ms` is the complete per-command pipeline from signal to result, including both DSP and MODEL steps.
- Do NOT write "294 ms inference time". Write "294–303 ms DSP/MFCC feature extraction" and "809 ms neural network classification".

Wireless implementation note: Bluetooth Classic SPP was tested as an alternative but was not retained because the Bluetooth stack reduced free heap and caused inference allocation failures on the TinyML sender. The final wireless prototype uses ESP-NOW on a second ESP32 receiver board (Heltec WiFi LoRa 32 V2, project `BC-ResNet-esp-now-oled`) with a fixed application token, packet format validation (magic/version/type), allowed-label validation, sequence numbers, and ACK feedback. This token check is useful for rejecting accidental packets, but it should not be described as strong cryptographic security.

Receiver functional test evidence (from `summary/receiver-logtxt`, a real serial monitor log at 115200 baud, NOT a formal user study): seq=1 command `talaa-disjoncteur` accepted with confidence 957/1000 (95.7%), seq=2 command `eftah-lbab` accepted with confidence 977/1000 (97.7%), receiver counters `accepted=2 rejected=0`, runtime free heap 254,756 bytes (seq=1) and 254,716 bytes (seq=2), and ACK successfully returned to the sender MAC `94:B9:7E:FE:E4:A0` for both. Confidence is reported in per-mille. Treat this as prototype functional testing, not a statistically valid success rate or packet-loss measurement.

Sender serial log evidence (from `summary/sender-log.txt`): `chaal-dow` accepted (confidence 988/1000, 98.8%, seq=1, ACK confirmed); `talaa-disjoncteur` first attempt rejected (score 0.39, below 0.80 threshold), second attempt accepted (confidence 988/1000, 98.8%, seq=2, ACK confirmed). After ESP-NOW stop: free heap 149,892 bytes, largest block 57.99 KB. DSP/MFCC times: 294 ms and 303 ms. Model time: 809 ms. Total: 1103 ms and 1112 ms.

Note: `summary/project-info.png` shows the Edge Impulse project with the title `DS-CNN` — this is a naming mistake by the student (the project name was not updated). The URL bar and project ID 996691 confirm it is the BCResNet project. This screenshot CAN be used as the BCResNet project dashboard screenshot, but the thesis caption must note that the displayed project name was not updated and the correct name is BCResNet.

---

## 2. Global Figure And Table Plan

Prepare these before writing, because the prompts refer to them.

| ID        | Where        | Figure or table                                                                                                | Source                                                                                              |
| --------- | ------------ | -------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------- |
| Fig. I.1  | Introduction | General workflow: data collection -> Edge Impulse -> BCResNet -> ESP32 live command -> ESP-NOW receiver action | Use `C:\Users\Admin\Desktop\pfe2026\pfe_master_workflow.svg` or redraw cleanly                      |
| Fig. 1.1  | Chapter 1    | Relationship between AI, machine learning, deep learning, and TinyML                                           | Draw your own conceptual hierarchy                                                                  |
| Fig. 1.2  | Chapter 1    | Cloud assistant vs local TinyML assistant                                                                      | Draw your own diagram, cite edge AI/TinyML references                                               |
| Fig. 1.3  | Chapter 1    | KWS pipeline: audio -> preprocessing -> MFCC -> model -> command/action                                        | Draw your own, cite KWS and Edge Impulse docs                                                       |
| Fig. 1.4  | Chapter 1    | MFCC extraction chain                                                                                          | Draw your own from MFCC theory, cite Davis and Mermelstein and Edge Impulse MFCC docs               |
| Fig. 1.5  | Chapter 1    | BC-ResNet / broadcasted residual concept                                                                       | Redraw from Kim et al. or cite the original figure if used                                          |
| Table 1.1 | Chapter 1    | Related work comparison: DS-CNN, ResNet, BC-ResNet, Edge Impulse ESP32 work                                    | Build from references                                                                               |
| Fig. 2.1  | Chapter 2    | Overall system architecture: offline training, TinyML sender, and ESP-NOW receiver                             | Draw from your actual system                                                                        |
| Table 2.1 | Chapter 2    | Darja command vocabulary and labels                                                                            | Use labels from `model_variables.h`                                                                 |
| Fig. 2.2  | Chapter 2    | Dataset collection protocol using Reco                                                                         | Draw from your collection workflow; cite Reco source                                                |
| Table 2.2 | Chapter 2    | Dataset distribution                                                                                           | Use dataset facts above                                                                             |
| Fig. 2.3  | Chapter 2    | Edge Impulse impulse design                                                                                    | Use `sammry/Impulse.png`                                                                            |
| Fig. 2.4  | Chapter 2    | MFCC parameters and output                                                                                     | Use `sammry/MFCC.png`                                                                               |
| Fig. 2.5  | Chapter 2    | BCResNet-v2 architecture                                                                                       | Draw from `train-script.py`                                                                         |
| Fig. 3.1  | Chapter 3    | Project folder structure                                                                                       | Use a cleaned tree from local files                                                                 |
| Fig. 3.2  | Chapter 3    | Training curves                                                                                                | Use `summary/training graph.png` — shows train/val accuracy rising to ~0.95 and loss dropping to ~0.25, ran for ~117 epochs |
| Fig. 3.3  | Chapter 3    | Confusion matrix and validation accuracy                                                                       | Use `summary/accuracy.png` — per-class diagonal confirmed, F1 scores per class visible in bottom row |
| Fig. 3.4  | Chapter 3    | Validation metrics                                                                                             | Use `summary/metric.png` — ROC AUC 1.00, precision 0.95, recall 0.95, F1 0.95                      |
| Fig. 3.5  | Chapter 3    | Feature explorer and Edge Impulse on-device estimate                                                           | Use `summary/Data explorer + on-device performance.png` — shows data clusters and inferencing 374 ms, peak RAM 58.8 KB, flash 79.3 KB with EON Compiler |
| Fig. 3.6  | Chapter 3    | Hardware prototype photo                                                                                       | YOU MUST TAKE THIS PHOTO: both Heltec boards, INMP441, breadboard, OLEDs active after a live command |
| Fig. 3.7  | Chapter 3    | TinyML sender firmware runtime flow                                                                            | Draw from `BCResNet-benchmark/src/main.cpp` |
| Fig. 3.8  | Chapter 3    | ESP-NOW command packet and ACK flow                                                                            | Draw from sender and receiver `main.cpp` files |
| Table 3.1 | Chapter 3    | Embedded benchmark table                                                                                       | Use `summary/sender-log.txt` METRIC_ROW values: flash 866.86 KB, arena 67.11 KB, audio 71.88 KB, model 809 ms; plus PlatformIO linker output 881,085 bytes flash, 120,944 bytes RAM |
| Table 3.2 | Chapter 3    | ESP-NOW receiver packet validation and live test log summary                                                   | Use `summary/receiver-logtxt`: seq=1 `talaa-disjoncteur` conf 957/1000 accepted ACK sent; seq=2 `eftah-lbab` conf 977/1000 accepted ACK sent; counters accepted=2 rejected=0; free heap 254,716 bytes; sender MAC 94:B9:7E:FE:E4:A0 |
| Table 3.3 | Chapter 3    | Command prefix-sharing groups with per-class F1 scores (confusion pattern analysis)                            | Per-class F1 scores CONFIRMED from `summary/accuracy.png` confusion matrix bottom row: afta7-elma=0.97, chaal-clima=0.97, chaal-dow=0.97, chaal-tv=0.97, eftah-garage=0.96, eftah-gaz=0.94, eftah-lbab=0.91, eghlak-garage=0.94, eghlak-gaz=0.92, eghlak-lbab=0.96, ekfel-elma=0.96, noise=0.98, tafi-clima=0.97, tafi-daw=0.90, tafi-disjoncteur=0.94, tafi-tv=0.94, talaa-disjoncteur=0.95. Lowest F1: tafi-daw (0.90) and eftah-lbab (0.91) — both are in high-confusion prefix groups. |
| Table 3.4 | Chapter 3    | Main `platformio.ini` settings for the BCResNet sender firmware with purpose explanation                        | Build from `BCResNet-benchmark/platformio.ini`. Include board, framework, partitions, extra scripts, build flags, lib_deps, lib_ignore, and stack size. |
| Appendix  | Appendix     | PlatformIO build/config screenshots or code excerpts                                                           | Use `BCResNet-benchmark/` (sender) and `BC-ResNet-esp-now-oled/` (receiver) files                            |

---

## 3. Folder-Style Writing Map And Prompts

### 00_Preliminaries

#### 00.01 Cover Page

Figures/tables before writing: none. Use the exact university model. Do not add images to the cover page.

Prompt:

```text
Write the English thesis cover-page text fields for a PFE report titled "Local Algerian Darja Voice Command Recognition for Smart Home Control Using TinyML on ESP32". Keep it formal and do not invent university, department, supervisor, or academic-year details. Leave placeholders for missing official fields. The student is working on a TinyML keyword spotting system using Edge Impulse, BCResNet, and Heltec LoRa32 V2.
```

#### 00.02 Dedication And Acknowledgments

Figures/tables before writing: none.

Prompt:

```text
Write a short, formal dedication and acknowledgments section for an English PFE thesis. Keep the tone respectful and simple. Mention family, supervisors, teachers, and people who helped with voice data collection only as placeholders if exact names are not provided. Do not exaggerate and do not include technical content.
```

#### 00.03 Lists Of Abbreviations, Figures, And Tables

Figures/tables before writing: prepare the final figure/table numbering after writing.

Prompt:

```text
Create a clean list of abbreviations for an English PFE thesis about TinyML keyword spotting on ESP32. Include KWS, TinyML, IoT, MCU, ESP32, ESP-NOW, ACK, I2S, VAD, MFCC, FFT, CNN, BCResNet, TFLM, EON, RAM, Flash, GPIO, OLED, and WAV. Define each term in one line. Do not add abbreviations that are not used in the thesis. (Note: ESP8266 was removed because the final receiver is ESP32-based; do not list it unless the thesis text actually mentions it.)
```

#### 00.04 Abstracts And Keywords

Figures/tables before writing: none. Write this only after Chapters 1 to 3 are done.

Prompt:

```text
Write a 180-220 word English abstract for a PFE thesis about a local Algerian Darja smart-home voice command system using TinyML. Include the problem, motivation, dataset, model, deployment, and measured results. Use these facts only: 100 speakers, 16 smart-home commands, 300 noise files, Edge Impulse BCResNet-v2, 16 kHz audio, 2 second window, MFCC, INT8 EON compiled deployment, Heltec LoRa32 V2, INMP441 microphone, validation accuracy 94.8%, weighted F1 0.95, estimated Edge Impulse inferencing time 374 ms, measured firmware model time around 810 ms and DSP around 287 ms if discussing live firmware, and ESP-NOW command transmission to a receiver with ACK feedback. Do not invent power consumption, wireless range, or packet-loss rate. End with 3 to 5 keywords.
```

---

### 01_General_Introduction

Target length: maximum 2 pages.

#### 01.01 Context And Motivation

Figures/tables before writing:

- Fig. I.1: project workflow.
- Optional Fig. 1.2 later in Chapter 1, not necessary in the introduction.

Prompt:

```text
Write the "Context and Motivation" subsection for an English PFE thesis about local voice command recognition for smart-home control using TinyML. Explain why voice interfaces are useful for accessibility and smart homes, then contrast cloud assistants with local embedded inference in terms of Internet dependence, privacy, latency, and support for Algerian Darja. Keep the style academic but clear. Cite the PFE proposal for the project motivation, and cite TinyML/Edge AI references when discussing local inference benefits: [R10], [R11], [R15]. Do not claim measured latency unless you clearly label it as this project's later evaluation.
```

#### 01.02 Problem Statement

Figures/tables before writing: none.

Prompt:

```text
Write the problem statement for this thesis in English. Focus on this scientific question: how can a deep-learning keyword spotting model be adapted to ESP32-class microcontroller constraints while maintaining acceptable recognition accuracy for Algerian Darja smart-home commands, a low-resource dialect context? Mention memory, computation, real-time behavior, dataset scarcity, and noisy environments. Cite Arabic dialect ASR limitations using [R17], [R18], [R19], and cite microcontroller KWS constraints using [R4], [R11]. End with one concise research question.
```

#### 01.03 Objectives And Contributions

Figures/tables before writing: none.

Prompt:

```text
Write the "Objectives and Contributions" subsection. Use these concrete objectives: collect and organize a Darja voice command dataset, train a compact BCResNet-v2 keyword spotting model in Edge Impulse, deploy the optimized INT8 EON model on Heltec LoRa32 V2, implement live I2S microphone inference with VAD, OLED feedback, local GPIO action, and ESP-NOW wireless command transmission to a receiver, and evaluate accuracy, memory, flash, latency, and functional receiver ACK behavior. Mention that the actual project implements 16 commands plus a noise label, with 100 speakers and 3 repetitions per speaker-command pair. Do not overstate beyond the available results. Cite [R5], [R9], [R10], [R11].
```

#### 01.04 Methodology Overview

Figures/tables before writing:

- Fig. I.1: workflow diagram.

Prompt:

```text
Write the methodology overview for the general introduction. Describe the workflow in logical order: command vocabulary definition, audio collection using Reco on Linux, dataset preparation for Edge Impulse, MFCC feature extraction, BCResNet-v2 training with Keras in Edge Impulse, INT8/EON deployment, PlatformIO firmware integration, live testing on Heltec LoRa32 V2 with INMP441, and ESP-NOW transmission of accepted commands to the receiver. Keep it high-level because Chapter 2 and Chapter 3 will give details. Refer to Fig. I.1. Cite Edge Impulse workflow and MFCC documentation using [R8], [R9], [R10].
```

#### 01.05 Thesis Organization

Figures/tables before writing: none.

Prompt:

```text
Write a short thesis organization paragraph. The thesis has three chapters required by the university guide: Chapter 1 presents theory and state of the art, Chapter 2 presents conception and methodology, and Chapter 3 presents implementation and evaluation. End by mentioning the general conclusion and perspectives. Keep it under 150 words.
```

---

### 02_Chapter_1_Theory_And_State_Of_The_Art

Suggested chapter title:

> Chapter 1: Artificial Intelligence, TinyML, and Voice Command Recognition

Supervisor priority for this chapter: begin with artificial intelligence and machine learning before going into the speech-recognition part. The first three subsections should take about 4 pages together: AI/ML/DL foundations, TinyML, and TinyML applications. After that, continue with the project-specific theory: smart-home voice interfaces, keyword spotting, Algerian Darja, MFCC, compact neural architectures, and Edge Impulse.

#### 1.1 Artificial Intelligence, Machine Learning, And Deep Learning

Figures/tables before writing:

- Fig. 1.1: relationship between AI, machine learning, deep learning, and TinyML.

Prompt:

```text
Write subsection 1.1, "Artificial Intelligence, Machine Learning, and Deep Learning". Start Chapter 1 with the general technical background requested by the supervisor. Define artificial intelligence as the broad field of building systems that perform tasks requiring human-like intelligence. Explain the relation between AI, machine learning, and deep learning: machine learning is a subfield of AI that learns patterns from data, while deep learning is a machine-learning approach based on multi-layer neural networks. Keep the explanation clear and academic, not philosophical. Give short examples relevant to engineering systems, such as classification, prediction, speech processing, and embedded decision-making. Refer to Fig. 1.1. Cite [R23] and [R24]. Do not mention project results in this subsection.
```

#### 1.2 From Machine Learning To TinyML

Figures/tables before writing: optional comparison table between cloud ML, edge AI, and TinyML.

Prompt:

```text
Write subsection 1.2, "From Machine Learning to TinyML". Explain how machine-learning models moved from cloud/server execution toward edge devices and then to microcontrollers. Define TinyML as the deployment of machine-learning inference on highly resource-constrained embedded devices. Discuss why TinyML is useful: lower Internet dependence, better privacy, lower communication latency, and operation on small low-cost hardware. Also explain the constraints: limited RAM, flash, CPU, energy, model size, static memory, quantization, and limited operators. Relate the explanation to ESP32-class devices without giving implementation details yet. Cite [R10], [R11], and [R15]. This subsection should stay theoretical and can be around 1 to 1.5 pages.
```

#### 1.3 TinyML Applications

Figures/tables before writing: optional table of TinyML application domains and examples.

Prompt:

```text
Write subsection 1.3, "TinyML Applications". Present the main application areas of TinyML before focusing on this thesis. Discuss examples such as wake-word and keyword spotting, anomaly detection in industrial equipment, wearable health monitoring, environmental sensing, gesture recognition, smart agriculture, and smart-home control. For each application type, explain why local inference on a small device is useful. Then narrow the discussion toward audio and smart-home command recognition as the application area selected in this project. Cite [R10], [R11], [R14], and [R15]. Keep this subsection factual and avoid promotional language. Together with subsections 1.1 and 1.2, this should complete the first 4 pages requested by the supervisor.
```

#### 1.4 Smart Home Voice Interfaces And Accessibility

Figures/tables before writing:

- Fig. 1.2: cloud assistant vs local TinyML assistant.

Prompt:

```text
Write subsection 1.4, "Smart Home Voice Interfaces and Accessibility". Explain how voice commands can support hands-free control for smart-home devices, especially for elderly users, visually impaired users, and people with reduced mobility. Then explain the limitations of cloud-based assistants for this use case: Internet dependence, privacy exposure, latency, and limited dialect support. Refer to Fig. 1.2. Cite the PFE proposal for project-specific motivation, and cite edge AI/TinyML benefits using [R10], [R11], [R15]. Keep the focus on why local embedded recognition is justified, not on general smart-home marketing.
```

#### 1.5 Keyword Spotting Versus General Speech Recognition

Figures/tables before writing:

- Fig. 1.3: KWS pipeline.

Prompt:

```text
Write subsection 1.5, "Keyword Spotting Versus General Speech Recognition". Define keyword spotting as closed-vocabulary detection of predefined words or short commands, and contrast it with large-vocabulary automatic speech recognition. Explain why KWS is suitable for ESP32-class smart-home control: smaller vocabulary, simpler output, lower compute, and direct action mapping. Mention that this project recognizes 16 Darja smart-home commands plus a noise class. Refer to Fig. 1.3. Cite [R3], [R4], [R11], and [R16].
```

#### 1.6 Algerian Darja As A Low-Resource Speech Context

Figures/tables before writing: none, optional map/table if you want to discuss dialect variation.

Prompt:

```text
Write subsection 1.6, "Algerian Darja as a Low-Resource Speech Context". Explain that dialectal Arabic speech recognition is harder than standard Arabic because of limited annotated data, dialect variation, code-switching, non-standard orthography, and local pronunciation differences. Relate this to Algerian Darja and smart-home commands: the system must learn short spoken commands from a locally collected dataset rather than relying on large public English datasets. Cite [R17], [R18], [R19], and optionally [R20] if discussing recent Algerian code-switching datasets. Do not claim that this project solves full ASR; it is limited-vocabulary KWS.
```

#### 1.7 Audio Signal Processing For KWS

Figures/tables before writing:

- Fig. 1.4: MFCC extraction chain.

Prompt:

```text
Write subsection 1.7, "Audio Signal Processing for Keyword Spotting". Explain the audio chain: microphone capture, sampling at 16 kHz, short-time framing, FFT/filterbanks, Mel scale, cepstral coefficients, and why MFCC features reduce raw audio into a compact representation suitable for neural networks. Relate the theory to this project's Edge Impulse MFCC settings: 13 coefficients, 20 ms frame length, 10 ms stride, 32 filters, FFT length 512, high frequency 8000 Hz, and 2 second windows. Refer to Fig. 1.4. Cite [R8], [R16], and the classic MFCC source [R21]. Keep equations optional and explain variables if included.
```

#### 1.8 Neural Architectures For Small-Footprint KWS

Figures/tables before writing:

- Table 1.1: related model comparison.
- Fig. 1.5: BC-ResNet concept.

Prompt:

```text
Write subsection 1.8, "Neural Architectures for Small-Footprint Keyword Spotting". Compare major model families used for KWS on constrained devices: CNNs, DS-CNN, residual networks, temporal convolutional approaches, and BC-ResNet. Explain that DS-CNN reduces computation using depthwise separable convolution, residual networks help deeper models train, and BC-ResNet uses broadcasted residual learning to obtain high accuracy with fewer computations and parameters. Relate this to the project choice of a 1D BCResNet-v2 architecture. Refer to Table 1.1 and Fig. 1.5. Cite [R4], [R5], [R6], and [R7].
```

#### 1.9 TinyML Toolchains And Edge Impulse

Figures/tables before writing: optional workflow diagram from Edge Impulse paper, or keep as text.

Prompt:

```text
Write subsection 1.9, "TinyML Toolchains and Edge Impulse". Present the role of Edge Impulse as an end-to-end workflow for embedded ML: data acquisition, feature extraction, training, testing, deployment, and performance estimation. Explain EON Compiler at a conceptual level as a deployment optimization that generates C/C++ inference code and reduces device overhead compared with standard interpreter-based deployment. Cite [R9] and [R10]. Relate this directly to the project: MFCC block, classifier, INT8 quantization, EON compiled export, and PlatformIO firmware integration.
```

#### 1.10 Synthesis And Positioning Of This Work

Figures/tables before writing:

- Table 1.1 completed.

Prompt:

```text
Write subsection 1.10, "Synthesis and Positioning of This Work". Summarize the chapter logic: AI contains machine learning, deep learning enables modern speech classification, TinyML brings inference to constrained devices, and KWS is an appropriate speech task for microcontroller smart-home control. Then summarize the literature gap: many KWS studies use English datasets such as Google Speech Commands, while Algerian Darja remains low-resource and microcontroller deployment adds severe memory and latency constraints. Position this thesis as an applied TinyML contribution: a locally collected Darja command dataset, BCResNet training in Edge Impulse, live ESP32 deployment, and wireless command transfer to a receiver for smart-home actions. Cite the most important references from Chapter 1: [R3], [R4], [R5], [R10], [R17], [R19]. End with a transition to Chapter 2.
```

---

### Chapter 2 System Conception and Methodology

Suggested chapter title:

> Chapter 2: System Conception and Methodology

#### 2.1 System Requirements and Design Constraints

Figures/tables before writing: optional requirements table.

Prompt:

```text
Write subsection 2.1, "Functional and Non-Functional Requirements". Separate functional requirements from non-functional constraints. Functional requirements: recognize Darja smart-home commands, reject noise/non-command audio, run locally without Internet, display recognition result, trigger at least one local GPIO action for light control, transmit accepted commands wirelessly to a receiver using ESP-NOW, validate received packets using the shared token and allowed-label checks, provide ACK feedback, and provide serial metrics. Non-functional constraints: ESP32-class memory/flash limits, real-time usability, privacy, reproducibility, simple hardware, and stable wireless behavior without breaking TinyML inference memory. Use the PFE proposal targets where relevant: 15-20 commands, more than 90 percent target accuracy, 16 kHz WAV, 1-2 second recordings, 100 speakers. Do not invent power results, wireless range, or packet-loss rate.
```

#### 2.2 Global System Architecture

Figures/tables before writing:

- Fig. 2.1: architecture diagram.

Prompt:

```text
Write subsection 2.2, "Global System Architecture". Describe the complete architecture in two views: the  development pipeline and the deployment embedded pipeline. the  development pipeline: Reco(application runs on fedora 44) audio recording on Linux, dataset organization, Edge Impulse upload, MFCC feature extraction, BCResNet training, INT8/EON export. deployment embedded pipeline: INMP441 microphone, I2S capture on Heltec LoRa32 V2, VAD trigger, 2 second audio window, Edge Impulse classifier, serial output, local GPIO action, ESP-NOW command broadcast, receiver packet validation, ACK response, and receiver LED action. Refer to Fig. 2.1. Cite [R8], [R9], [R10], [R12], and [R22].
```

#### 2.3 Command Vocabulary And Label Design

Figures/tables before writing:

- Table 2.1: label list with command category and action.

Prompt:

```text
Write subsection 2.3, "Command Vocabulary and Label Design". Present the command list as a closed vocabulary for smart-home control. Use these labels: afta7-elma, chaal-clima, chaal-dow, chaal-tv, eftah-garage, eftah-gaz, eftah-lbab, eghlak-garage, eghlak-gaz, eghlak-lbab, ekfel-elma, tafi-clima, tafi-daw, tafi-disjoncteur, tafi-tv, talaa-disjoncteur, plus noise. Organize commands by function: lighting, climate, water, gas, garage, door, TV, electricity, and rejection/noise. Explain why a noise class is needed. Refer to Table 2.1. Do not translate uncertain Darja meanings unless confirmed by the student( i'm the student: create a table with all commands and translation, you can add something if it necessary), place the table at the most propriate place. make sure that the (Gaz, Electricity and water) mean to controll the main home perpose, not like a electricity-switch or water for example
```

#### 2.4 Dataset Collection Protocol Using Reco

Figures/tables before writing:

- Fig. 2.2: collection protocol.
- Optional screenshot or link for Reco.

Prompt:

```text
Write subsection 2.4, "Dataset Collection Protocol Using Reco". Explain that audio samples were collected using Reco, an open-source Linux audio recorder, then organized into speaker and command folders. Describe the intended protocol: 100 speakers, balanced gender where possible, repeated recordings per command, 16 kHz mono WAV target, 1-2 second clips, quiet and realistic noise conditions, consistent labels, and manual checking. Mention the actual local dataset facts: 100 speakers, 16 commands, 3 repetitions per speaker-command pair, 4,800 command recordings, and a separate noise dataset of 300 WAV files. Cite Reco using [R13] when mentioning the recording tool. Do not claim that Reco performs ML; it is only an audio recording tool.
```

#### 2.5 Dataset Preparation, Splitting, And Quality Control

Figures/tables before writing:

- Table 2.2: dataset distribution.

Prompt:

```text
Write subsection 2.5, "Dataset Preparation, Splitting, and Quality Control". Describe how raw recordings should be checked for label consistency, clip duration, sampling format, corrupted files, and class balance before training. Use local numbers: `voice_dataset_report.csv` contains 1,600 speaker-command rows, 100 speakers, 16 commands, and 4,800 command audio files. The local Edge Impulse dataset split found in the folder is 4,416 training WAV files and 384 testing WAV files, and a separate noise dataset has 300 WAV files. Explain the importance of a held-out test set for unseen data and of a noise class for false-positive rejection. Cite Edge Impulse dataset/testing guidance [R10] and [R8] if discussing feature generation.
```

#### 2.6 Edge Impulse Impulse Design

Figures/tables before writing:

- Fig. 2.3: `sammry/Impulse.png`.
- Fig. 2.4: `sammry/MFCC.png`.

Prompt:

```text
Write subsection 2.6, "Edge Impulse Impulse Design". Describe the impulse as a sequence of blocks: time-series audio input, Audio MFCC processing block, Classification learning block, and output features. Use project values: 2,000 ms window size, 200 ms window increase, 16 kHz frequency, MFCC with 13 coefficients, 20 ms frame length, 10 ms frame stride, 32 filters, FFT length 512, and high frequency 8000 Hz. Explain why MFCC is appropriate for human speech and compact MCU inference. Refer to Fig. 2.3 and Fig. 2.4. Cite [R8], [R9], and [R10].
```

#### 2.7 BCResNet-v2 Model Design

Figures/tables before writing:

- Fig. 2.5: architecture diagram drawn from `train-script.py`.

Prompt:

```text
Write subsection 2.7, "BCResNet Model Design". Explain the model architecture implemented in `train-script.py`: input reshaped into MFCC frames with 13 features, a Conv1D stem with 24 filters, six broadcast/residual-inspired 1D convolution blocks with filters 24, 32, 32, 48, 48, 48 and dilation rates 1, 2, 4, 8, 1, 2, followed by global average pooling, dropout 0.4, and a softmax classifier. Explain the use of Adam with learning rate 0.001, categorical cross-entropy with label smoothing 0.05, batch size 32, early stopping, and ReduceLROnPlateau. Relate the design to BC-ResNet literature without claiming it is identical to the original paper. Cite [R5] and [R6].
```

#### 2.8 Evaluation Protocol And Metrics

Figures/tables before writing: none, metrics will be shown in Chapter 3.

Prompt:

```text
Write subsection 2.8, "Evaluation Protocol and Metrics". Define the metrics used to evaluate the system: validation accuracy, loss, confusion matrix, precision, recall, F1 score, ROC AUC, model flash, full sketch flash, tensor arena RAM, audio buffer RAM, free heap, DSP/MFCC time, neural network classification time, total inference time, ESP-NOW accepted/rejected packet counts, and ACK status. Explain why both cloud/studio estimates and real on-device measurements are needed, and why inference metrics and receiver functional logs evaluate different parts of the prototype. Cite [R10], [R11], [R14], and [R22]. Do not report results here; only define the protocol and defer results to Chapter 3.
```

#### 2.9 Embedded Prototype Design Choices

Figures/tables before writing:

- Optional hardware block diagram or wiring table.

Prompt:

```text
Write subsection 2.9, "Embedded Prototype Design Choices". Justify the selected hardware and firmware design: Heltec WiFi LoRa 32 V2 as ESP32 TinyML sender, INMP441 I2S microphone for digital audio input, onboard SSD1306 OLED for feedback, GPIO23 local LED output for a demonstrable action, ESP-NOW for low-overhead wireless command transfer to a SECOND Heltec WiFi LoRa 32 V2 (ESP32) receiver running the `BC-ResNet-esp-now-oled` firmware, GPIO25 onboard active-LOW LED and live OLED label display on the receiver for command-execution feedback, and PlatformIO with Arduino framework for development. Include the wiring table: INMP441 VDD to 3.3V, GND to GND, SD to GPIO36, SCK to GPIO32, WS to GPIO33, L/R to GND. Explain that VAD-triggered recording avoids continuously running neural inference, and that the wireless sender is deferred until a valid command is detected to protect inference memory. Cite Heltec board information [R12], TFLM/microcontroller constraints [R11], and ESP-NOW documentation [R22].
```

---

### Chapter3 Implementation, Deployment, and Evaluation

Suggested chapter title:

> Chapter 3: Implementation, Deployment, and Evaluation

#### 3.1 Development Environment And Project Organization

Figures/tables before writing:

- Fig. 3.1: cleaned project tree.

Prompt:

```text
Write subsection 3.1, "Development Environment and Project Organization". Describe the local project organization using the BCResNet root, `train-script.py`, `sammry/`, and `BCResNet-benchmark/`. Explain that `BCResNet-benchmark` is a PlatformIO project containing `platformio.ini`, `platformio_edge_impulse.py`, `src/main.cpp`, and the Edge Impulse exported library under `lib/BCResNet`. Mention Edge Impulse Studio for training and PlatformIO/Arduino for firmware. Refer to Fig. 3.1. Do not include long code listings; reserve code excerpts for appendices.
```

#### 3.2 Training Implementation In Edge Impulse

Figures/tables before writing:

- Fig. 2.5 may be referenced again if needed.

Prompt:

```text
Write subsection 3.2, "Training Implementation in Edge Impulse". Explain how the Keras model is defined in `train-script.py` within the Edge Impulse expert/custom training environment. Describe the training setup: 120 epochs maximum, Adam optimizer, learning rate 0.001, label smoothing 0.05, batch size 32, early stopping with patience 20, and ReduceLROnPlateau with patience 7. Explain why early stopping and learning-rate reduction are useful for avoiding overfitting and stabilizing training. Cite [R5], [R8], and [R10]. Do not invent training hardware or duration if not available.
```

#### 3.3 Training Results And Validation Analysis

Figures/tables before writing:

- Fig. 3.2: `sammry/training graph.png`.
- Fig. 3.3: `sammry/accuracy.png`.
- Fig. 3.4: `sammry/metric.png`.
- Fig. 3.5: `sammry/Data explorer + on-device performance.png`.

Prompt:

```text
Write subsection 3.3, "Training Results and Validation Analysis". Use only these visible project results: validation accuracy 94.8%, validation loss 0.25, weighted precision 0.95, weighted recall 0.95, weighted F1 score 0.95, and ROC AUC 1.00. Describe the training curves: accuracy rises quickly and then stabilizes, while loss decreases and remains low, with some validation fluctuation. Analyze the confusion matrix at a high level: most commands are correctly classified, while errors occur between phonetically similar or acoustically close classes and the noise class. In the final paragraph, discuss the prefix-sharing confusion pattern observed in this project: commands sharing the same verb prefix (e.g., "efta-" group: eftah-garage, eftah-lampe, eftah-chambre; "eghlak-" group: eghlak-gaz, eghlak-porte) show higher mutual confusion than commands with distinct word beginnings. Connect this observation to the prefix bias problem documented in recent KWS literature [R27], which reported that accuracy for same-prefix keyword groups can collapse from around 95-99% AUC (normal KWS performance) to approximately 31% AUC. The per-class F1 scores in this project (ranging from 0.90 to 0.98) are consistent with this pattern: commands within shared-prefix groups tend to have lower F1 values than commands with unique onsets. Refer to Fig. 3.2, Fig. 3.3, and Fig. 3.4. Do not invent per-class values beyond what is visible in the screenshot.
```

#### 3.4 Model Export And PlatformIO Integration

Figures/tables before writing: optional code-flow diagram for deployment.

Prompt:

```text
Write subsection 3.4, "Model Export and PlatformIO Integration". Explain how the trained Edge Impulse model was exported as an INT8 EON compiled C++ library and placed under `BCResNet-benchmark/lib/BCResNet`. Describe the need for `platformio_edge_impulse.py` because the Edge Impulse export is nested and PlatformIO does not automatically compile all required Edge Impulse, TensorFlow Lite Micro, ESP-NN, and DSP source files. Mention key `platformio.ini` choices: board `heltec_wifi_lora_32_V2`, Arduino framework, `huge_app.csv`, `EI_PORTING_ARDUINO=1`, `DEIDSP_QUANTIZE_FILTERBANK=0`, stack size 8192, OLED dependency, and `lib_ignore = BCResNet`. Cite [R9], [R10], and [R11].
```

#### 3.5 Firmware Architecture And Live Inference Flow

Figures/tables before writing:

- Fig. 3.7: firmware runtime flow.

Prompt:

```text
Write subsection 3.5, "Firmware Architecture and Live Inference Flow". Describe the firmware in `src/main.cpp`: serial initialization, OLED initialization, I2S setup for INMP441, Edge Impulse classifier initialization, 100 ms audio chunks, RMS-based VAD threshold of 150, 300 ms pre-roll buffer, recording a 2 second model window, running `run_classifier()`, selecting the best label, rejecting predictions below 0.80 or equal to `noise`, displaying results on OLED, printing timing and class scores on serial, and controlling GPIO23 for light commands. Refer to Fig. 3.7. Explain why VAD and pre-roll improve live usability. Do not paste long code.
```

#### 3.6 Hardware Prototype

Figures/tables before writing:

- **Fig. 3.6** *(📷 YOU MUST TAKE THIS PHOTO — no existing file covers this)*: A clear, well-lit photo of both boards. Show:
  - TinyML sender: Heltec WiFi LoRa 32 V2 + INMP441 on breadboard + GPIO23 LED + OLED displaying a recognized label.
  - ESP-NOW receiver: second Heltec WiFi LoRa 32 V2 + OLED showing the received label and confidence bar.
  - Tip: take it right after a live command fires so both OLEDs are active simultaneously.
- **Table 3.1** *(included inline in text)*: INMP441 wiring table — values confirmed from `BCResNet-benchmark/IMPLEMENTATION_NOTES.md` and firmware.

| INMP441 Pin | Heltec LoRa32 V2 Pin | Signal Role |
|---|---|---|
| VDD | 3.3V | Microphone power supply |
| GND | GND | Ground |
| SD | GPIO 36 | I2S serial data — digitized audio |
| SCK | GPIO 32 | I2S bit clock (BCLK) |
| WS | GPIO 33 | I2S word select / frame sync (LRCLK) |
| L/R | GND | Selects right mono channel |

Prompt:

```text
Write subsection 3.6, "Hardware Prototype". Describe both the TinyML sender and the ESP-NOW receiver.

Sender: Heltec WiFi LoRa 32 V2 (ESP32, 240 MHz, 4 MB flash, onboard SSD1306 OLED 128×64). The INMP441 I2S MEMS microphone is wired via four signal lines: serial data on GPIO 36, bit clock on GPIO 32, word select on GPIO 33, L/R tied to GND for the right mono channel. Power is 3.3V. Present the wiring as Table 3.1. Explain each signal: SCK clocks individual audio bits; WS marks the boundary of each sample frame; SD carries the digitized PCM samples; L/R grounded forces the right-channel mono output, which the firmware reads with I2S_CHANNEL_FMT_ONLY_RIGHT. A GPIO23 LED on the sender gives a visible local action for light commands (chaal-dow, tafi-daw). Refer to Fig. 3.6.

Receiver: A second Heltec WiFi LoRa 32 V2 running BC-ResNet-esp-now-oled. No microphone. It listens over ESP-NOW, validates incoming packets (magic, version, token, allowed-label), blinks the onboard GPIO25 active-LOW LED, updates the onboard SSD1306 OLED (SDA GPIO4, SCL GPIO15, RST GPIO16) with the label and a confidence progress bar, and sends an ACK back to the sender. Relay output is defined on GPIO26 in the firmware; mention relay integration only if confirmed in the final prototype.

Cite [R12] for the Heltec board. Do not paste code listings.
```

---

#### 3.7 ESP-NOW Wireless Command Link

Figures/tables before writing:

- **Fig. 3.8** *(draw this as a two-column sequence diagram — no existing file covers this)*: Show sender (left) and receiver (right) with the following exchange:
  ```
  Sender                             Receiver
  ──────                             ────────
  [Valid command accepted]
        │
  espnow_start()   ────────────>  [WiFi STA + Ch 1]
  esp_now_send()   ── COMMAND ───>  on_espnow_receive()
  (FF:FF:FF:FF:FF:FF)                    │
                                     validate_packet()
                                     oled_show_label()
                                     send_ack()
        │          <─── ACK ──────
  on_espnow_receive()
  espnow_ack_received = true
  espnow_stop()
  ```
- **Table 3.2** *(build from firmware constants in sender and receiver `main.cpp`)*: ESP-NOW packet fields.

| Field | Type | Size | Value / Purpose |
|---|---|---|---|
| `magic` | uint32_t | 4 B | `0x4252434E` — BCResNet packet marker |
| `version` | uint8_t | 1 B | `1` — protocol version |
| `type` | uint8_t | 1 B | `1` = COMMAND, `2` = ACK |
| `sequence` | uint16_t | 2 B | Increasing counter per command sent |
| `token` | char[20] | 20 B | `"BCRESNET_PFE2026"` — shared app token |
| `label` | char[24] | 24 B | Accepted command string, e.g. `"chaal-dow"` |
| `confidence_permille` | uint16_t | 2 B | Score × 1000 (e.g. 988 = 98.8%) |

Prompt:

```text
Write subsection 3.7, "ESP-NOW Wireless Command Link". Describe the wireless layer between the TinyML sender and the ESP-NOW receiver.

Transport choice: ESP-NOW is selected over Bluetooth Classic SPP and Wi-Fi TCP because it works at the 802.11 MAC layer without a router or association handshake, has a sub-millisecond initialization time per call, and leaves significantly more heap available than Bluetooth Classic. During this project, Bluetooth Classic SPP was tested first but abandoned because its stack prevented the TensorFlow Lite Micro tensor arena from allocating correctly, causing inference failures.

Packet format: every command is encoded as an `EspNowCommandPacket` struct (packed, 53 bytes) containing the fields in Table 3.2. The shared token `BCRESNET_PFE2026` acts as an application-level guard against accidental or foreign packets; this is not cryptographic security.

Send flow: after a valid command is accepted by the classifier, `espnow_start()` initializes NVS flash, the network interface, the event loop, Wi-Fi in STA mode, ESP-NOW, and registers the broadcast peer (FF:FF:FF:FF:FF:FF) on channel 1. `esp_now_send()` transmits the packet. The sender waits up to 250 ms for the send callback and up to 1000 ms for the ACK. A 1500 ms duplicate cooldown prevents re-sending the same label immediately. After the exchange, `espnow_stop()` tears down the Wi-Fi and ESP-NOW stack to return that memory to the heap before the next inference window begins.

Receive flow: the receiver calls `on_espnow_receive()` on each incoming packet. `validate_packet()` checks exact length, magic, version, type, shared token, and whether the label is in the allowed whitelist. Rejected packets increment `rejected_packets`. Accepted packets increment `accepted_packets`, call `oled_show_label()` to render the label and confidence bar on the receiver OLED, print `[CMD]` and `[STATS]` to serial, and call `send_ack()` to unicast the ACK back to the sender MAC.

Confirmed receiver-side test evidence (from `summary/receiver-logtxt`, prototype functional test only): seq=1 `talaa-disjoncteur` confidence 957/1000 (95.7%) accepted, ACK sent; seq=2 `eftah-lbab` confidence 977/1000 (97.7%) accepted, ACK sent; counters accepted=2 rejected=0; runtime free heap 254,716–254,756 bytes.

Refer to Fig. 3.8 and Table 3.2. Cite [R22].
```

---

#### 3.8 On-Device Performance And Benchmark Results

Figures/tables before writing:

- **Fig. 3.5** is already used in section 3.3 for the feature explorer and on-device estimate. Do NOT reuse it here with a new number. Instead, refer back to it: *"(see Fig. 3.5, p. X)"*.
- **Table 3.3** *(build from `summary/sender-log.txt` + PlatformIO build output)*: full benchmark table.

| Metric | Source | Measured Value |
|---|---|---|
| Edge Impulse estimated inferencing time | Fig. 3.5 (on-device estimate) | 374 ms |
| Edge Impulse estimated peak RAM | Fig. 3.5 | 58.8 KB |
| Edge Impulse estimated flash | Fig. 3.5 | 79.3 KB |
| Sender runtime sketch size (`ESP.getSketchSize()`) | METRIC_ROW col 4, `summary/sender-log.txt` | **866.86 KB** |
| Sender full sketch (PlatformIO linker) | PlatformIO build output | 881,085 bytes (~860.43 KB) |
| Sender static RAM (PlatformIO linker) | PlatformIO build output | 120,944 bytes (~118.11 KB) |
| Tensor arena | METRIC_ROW col 5 | **67.11 KB** (68,723 bytes) |
| Audio buffers | METRIC_ROW col 6 | **71.88 KB** |
| Neural network classification time | `[INF] MODEL=809ms` | **809 ms** |
| DSP/MFCC feature extraction (run 1) | `[INF] DSP/MFCC=294ms` | **294 ms** |
| DSP/MFCC feature extraction (run 2–3) | `[INF] DSP/MFCC=303ms` | **303 ms** |
| Total per-command pipeline (run 1) | `[INF] TOTAL=1103ms` | **1103 ms** |
| Total per-command pipeline (run 2–3) | `[INF] TOTAL=1112ms` | **1112 ms** |
| Sender free heap after ESP-NOW stop | `[ESP-NOW] Stopped` line | 149,892 bytes |
| Sender largest free block after ESP-NOW stop | `[ESP-NOW] Stopped` line | 57.99 KB |
| Receiver flash (PlatformIO linker) | PlatformIO build output | 768,441 bytes (23.0%) |
| Receiver static RAM (PlatformIO linker) | PlatformIO build output | 43,952 bytes (13.4%) |
| Receiver runtime free heap | `[STATS]` lines, `summary/receiver-logtxt` | 254,716–254,756 bytes |

Prompt:

```text
Write subsection 3.8, "On-Device Performance and Benchmark Results". Report performance metrics for both the TinyML sender and the ESP-NOW receiver.

Distinguish two measurement sources: (1) Edge Impulse studio estimates from Fig. 3.5, which reflect model-only execution on a reference target without audio capture, OLED, or wireless stack; and (2) firmware measurements from the sender serial log and PlatformIO build output, which reflect the full deployed system.

Edge Impulse estimates (Fig. 3.5, EON Compiler, Heltec LoRa32 V2 target): 374 ms inferencing time, 58.8 KB peak RAM, 79.3 KB flash.

Sender firmware measurements: At runtime, `ESP.getSketchSize()` reports 866.86 KB (METRIC_ROW column 4 from `summary/sender-log.txt`). The PlatformIO linker reports 881,085 bytes of flash used and 120,944 bytes of static RAM. The additional flash beyond the 79.3 KB model estimate comes from TensorFlow Lite Micro operator kernels, ESP-NN, ESP-DSP, Edge Impulse SDK, OLED driver, and ESP-NOW initialization code. The tensor arena is 67.11 KB (68,723 bytes). Audio buffers occupy 71.88 KB. From the `[INF]` lines in the sender log: neural network classification takes 809 ms per command (MODEL time); DSP/MFCC feature extraction takes 294–303 ms (DSP/MFCC time); the total per-command pipeline time is 1103–1112 ms. These three figures are distinct: do not add them all together or present 294 ms as the inference time. After each ESP-NOW exchange, the sender free heap is 149,892 bytes with a largest contiguous block of 57.99 KB.

Receiver firmware measurements: The BC-ResNet-esp-now-oled build uses 768,441 bytes of flash (23.0% of available) and 43,952 bytes of static RAM (13.4%) at link time. The runtime free heap from the receiver serial log is 254,716–254,756 bytes, confirming ample RAM for continuous packet handling.

Explain the gap between Edge Impulse estimate and firmware measurement: the 374 ms estimate covers `run_classifier()` only under ideal conditions, while the 809 ms measurement includes the full EON inference loop inside the firmware timing harness, with I2S DMA overhead, OLED calls, and the ESP-NOW start/stop cycle all contributing to the total 1103–1112 ms pipeline.

Refer to Table 3.3. Refer back to Fig. 3.5 (section 3.3). Cite [R9], [R10], [R11], and [R14].
```

---

#### 3.9 Functional Live-Mode Testing

Figures/tables before writing:

- **Fig. 3.9** *(optional — 📷 screenshot or phone photo of the serial monitor)*: Show the terminal output from `summary/sender-log.txt` — the `[VAD]`, `[REC]`, `[METRIC_ROW]`, `[INF]`, label score list, `[ACT]`, and `[ESP-NOW]` lines for one accepted command. This is the best figure to show the full per-command cycle.
- **Fig. 3.10** *(optional — 📷 take a photo)*: The receiver board OLED after a command arrives — large label text centered, confidence percentage, and filled progress bar.
- **Table 3.4** *(build from both logs)*: Live test evidence summary.

Sender log (`summary/sender-log.txt`):

| # | Label | VAD RMS | Full RMS | Score | Outcome | ACK |
|---|---|---|---|---|---|---|
| 1 | chaal-dow | 533 | 726 | 988/1000 (98.8%) | Accepted | seq=1 confirmed |
| 2 | talaa-disjoncteur | 1317 | 1232 | 390/1000 (39.0%) | **REJECTED** | — |
| 3 | talaa-disjoncteur | 1688 | 1747 | 988/1000 (98.8%) | Accepted | seq=2 confirmed |

Receiver log (`summary/receiver-logtxt`):

| seq | Label | Confidence | Outcome | ACK sent to | Free heap |
|---|---|---|---|---|---|
| 1 | talaa-disjoncteur | 957/1000 (95.7%) | Accepted | 94:B9:7E:FE:E4:A0 | 254,756 B |
| 2 | eftah-lbab | 977/1000 (97.7%) | Accepted | 94:B9:7E:FE:E4:A0 | 254,716 B |

Prompt:

```text
Write subsection 3.9, "Functional Live-Mode Testing". Describe the end-to-end test procedure and report the concrete evidence from the two serial logs.

Test procedure (sender side): Power the Heltec board over USB, open serial monitor at 115200 baud. After boot, the firmware prints the banner and waits for `[OK] I2S / INMP441 initialized` and `[OK] BCResNet-v2 loaded (17 classes, arena=68723 bytes)`. During idle, the OLED shows `LISTENING...` with the current RMS. When speech crosses the VAD threshold (RMS > 150), `[VAD] Speech detected!` prints and the OLED shows `RECORDING... Keep speaking!`. After the 2-second window, `[THINKING...]` appears. The serial then prints the `[METRIC_ROW]` line, the `[INF]` timing line (TOTAL, DSP/MFCC, MODEL), and all 17 per-class scores. Accepted commands show `>>> label (xx.x%)`. Rejected commands show `REJECTED (label=score)`. For light commands (chaal-dow, tafi-daw), `[ACT] LED ON/OFF` prints and GPIO23 changes state. Then the ESP-NOW exchange begins.

Test evidence from sender log (Table 3.4, separate functional test session): command `chaal-dow` was spoken (VAD RMS 533, full RMS 726), classified at 988/1000 (98.8%), GPIO23 LED turned ON, ESP-NOW ACK confirmed for seq=1 (TOTAL=1103 ms, DSP=294 ms, MODEL=809 ms). Command `talaa-disjoncteur` was spoken twice: first attempt rejected (score 0.39, below 0.80 threshold — the rejection mechanism is confirmed working); second attempt accepted at 988/1000 (98.8%), ACK confirmed for seq=2 (TOTAL=1112 ms, DSP=303 ms, MODEL=809 ms). After each ESP-NOW stop, sender free heap was 149,892 bytes, largest block 57.99 KB.

Test evidence from receiver log (Table 3.4, separate functional test session): seq=1 `talaa-disjoncteur` confidence 957/1000 (95.7%) accepted, ACK sent; seq=2 `eftah-lbab` confidence 977/1000 (97.7%) accepted, ACK sent; counters accepted=2 rejected=0; runtime free heap 254,716–254,756 bytes. The receiver OLED displayed the label and a filled confidence bar (refer to Fig. 3.10 if the photo is available).

Note: The two logs are from different test sessions. Do not present them as a continuous run or compute a combined success rate from them.

Clearly label this section as prototype functional testing, not a formal user study or statistically validated success rate. Confidence values are in per-mille. Refer to Table 3.4 and optionally Fig. 3.9 and Fig. 3.10. Include placeholders for additional commands tested if more logs are available.
```

---

#### 3.10 Comparative Discussion

Figures/tables before writing:

- **Table 3.5** *(build from local benchmark notes for all three models)*: three-model comparison.

| Metric | DS-CNN | TC-ResNet | BCResNet-v2 (this work) |
|---|---|---|---|
| Validation accuracy | 74.71% | N/A (not recorded) | **94.8%** |
| Edge Impulse model flash | N/A | N/A | 79.3 KB |
| Full sketch flash | ~531–533 KB | ~460.36 KB | ~866.86 KB* |
| Tensor arena RAM | ~48.70 KB | ~45.34 KB | **67.11 KB** |
| NN classification time | ~861 ms | ~2157 ms | **809 ms** |
| DSP/MFCC time | ~233 ms | ~291 ms | 294–303 ms |
| Dataset | Darja 16 cmds | Darja 16 cmds | Darja 16 cmds |

*BCResNet-v2 sketch includes ESP-NOW stack, OLED driver, and receiver firmware dependencies not present in earlier builds.

Prompt:

```text
Write subsection 3.10, "Comparative Discussion". Compare DS-CNN, TC-ResNet, and BCResNet-v2 using only the values in Table 3.5; do not invent figures.

DS-CNN: validation accuracy 74.71%, sketch ~531–533 KB, tensor arena ~48.70 KB, NN model time ~861 ms, DSP ~233 ms. The accuracy is too low for reliable Darja KWS at home automation confidence levels, despite the smaller tensor arena.

TC-ResNet: sketch ~460.36 KB, tensor arena ~45.34 KB, NN model time ~2157 ms, DSP ~291 ms. The model time of 2157 ms is 2.7 times slower than BCResNet-v2 on the same ESP32 hardware, making the per-command pipeline uncomfortably long for interactive use. Validation accuracy for TC-ResNet on this dataset was not recorded.

BCResNet-v2: validation accuracy 94.8%, NN model time 809 ms, DSP 294–303 ms, tensor arena 67.11 KB, runtime sketch 866.86 KB. Best accuracy and fastest model time among the three. The tensor arena is larger than the earlier models but remains within the ESP32 budget alongside the 71.88 KB audio buffers. The larger sketch size reflects the addition of the ESP-NOW stack and OLED driver, which the earlier builds did not include; this must be noted when comparing sketch sizes.

State explicitly that this comparison should be interpreted with care: the three models were not necessarily trained on identical dataset splits, with identical preprocessing, or benchmarked with the same firmware revision. DS-CNN and TC-ResNet measurements come from earlier builds without ESP-NOW. Any metric not confirmed from local logs should be marked as a placeholder.

Cite [R4] (DS-CNN baseline), [R5] (BCResNet-v2), [R7] (depthwise KWS on ESP32), [R9] (EON compiler).
```

---

#### 3.11 Technical Challenges And Limitations

Figures/tables before writing:

- **Table 3.6** *(optional but recommended — build from `IMPLEMENTATION_NOTES.md`)*: Challenges and fixes.

| # | Challenge | Root Cause | Fix |
|---|---|---|---|
| 1 | PlatformIO cannot compile EI export | Nested `lib/BCResNet/` not auto-detected | Custom `platformio_edge_impulse.py` pre-build script |
| 2 | Duplicate linker symbols | PlatformIO compiled EI sources twice | `lib_ignore = BCResNet` in `platformio.ini` |
| 3 | Missing `SSD1306Wire.h` | OLED library not declared | Added ThingPulse dep in `lib_deps` |
| 4 | OLED pin macros undefined | Heltec variant missing SDA/SCL/RST macros | `#ifndef` fallbacks (GPIO4, GPIO15, GPIO16) |
| 5 | I2S format build warning | `I2S_COMM_FORMAT_I2S` deprecated in ESP-IDF ≥ 4 | Version-guarded macro for `I2S_COMM_FORMAT_STAND_I2S` |
| 6 | Bluetooth Classic SPP heap conflict | BT stack left too little free heap for TinyML arena | Removed BT; switched to deferred `espnow_start()`/`espnow_stop()` |
| 7 | ESP-NOW and TinyML RAM conflict | Wi-Fi stack resident during inference | `espnow_start()` called only after classification, `espnow_stop()` before next window |
| 8 | VAD false triggers | Ambient noise near 150.0 RMS threshold | Threshold tuned empirically; noise class rejects low-confidence results |
| 9 | I2S silence on microphone | L/R pin left floating | L/R must be grounded for mono right channel |

Prompt:

```text
Write subsection 3.11, "Technical Challenges and Limitations". Split into implementation challenges and system limitations.

Implementation challenges (one paragraph per item, refer to Table 3.6):

1. Edge Impulse PlatformIO integration: the EI export is nested inside `lib/BCResNet/` instead of directly in `lib/`. PlatformIO does not automatically compile nested EI, TFLM, ESP-NN, and ESP-DSP sources. A custom pre-build script `platformio_edge_impulse.py` was written to enumerate and compile each required file, including the EON-compiled model source `tflite_learn_996691_5_compiled.cpp`. Without this script, the build fails with missing TFLM operator linker errors.

2. Duplicate symbol risk: if PlatformIO processes `lib/BCResNet` as a normal library at the same time as the custom script, duplicate symbol linker errors occur. Fixed with `lib_ignore = BCResNet`, giving the script full ownership of the EI build.

3. OLED driver and pin definitions: the `SSD1306Wire.h` header requires the ThingPulse library to be explicitly declared. Some Heltec variants provide pin macros automatically; others do not. `#ifndef` fallbacks for GPIO4, GPIO15, GPIO16 were added to ensure the OLED initializes on any Heltec variant.

4. I2S format deprecation: ESP-IDF 4.x renamed `I2S_COMM_FORMAT_I2S` to `I2S_COMM_FORMAT_STAND_I2S`. An ESP-IDF version macro guard selects the correct constant without breaking older builds.

5. Bluetooth Classic versus ESP-NOW: Bluetooth Classic SPP was tested first as the wireless transport but was abandoned because its heap consumption prevented the TensorFlow Lite Micro arena from initializing. The final design uses ESP-NOW with a start/stop pattern: `espnow_start()` runs only after a valid command is classified, and `espnow_stop()` immediately releases the stack before the next audio recording window.

6. VAD threshold tuning: the RMS threshold of 150.0 was set empirically. Too low triggers false positives from ambient noise; too high misses quiet speech. The 300 ms pre-roll buffer reduces the impact of VAD onset delay.

System limitations:

1. Validation versus live accuracy: 94.8% is measured on the Edge Impulse held-out test set, which was recorded in conditions similar to the training data. Live performance may vary with background noise, microphone distance, speaker diversity, and room acoustics.

2. Prefix confusion: commands sharing verb prefixes (eftah-, eghlak-, tafi-) are more confusable, as confirmed by the lower per-class F1 scores for tafi-daw (0.90) and eftah-lbab (0.91) in the confusion matrix. This is consistent with the prefix-bias problem in KWS literature [R27].

3. Dataset scope: 100 speakers, 3 repetitions per speaker-command pair. Meets the PFE proposal target but is small relative to large-scale benchmarks. Speaker diversity, recording environment, and cross-dialect variation are not fully characterized.

4. No power measurement: power draw under inference, idle, and transmission was not measured, which would be necessary for battery-powered deployment.

5. Prototype-level testing only: the system was verified through serial log functional testing with two confirmed accepted commands per session log, not through a controlled user study.

6. Relay integration: GPIO26 is defined in the receiver firmware; relay operation should only be described in the thesis if physically verified in the final prototype.

Cite [R11] (TinyML constraints), [R27] (prefix-bias), [R22] (ESP-NOW).
```

---

### 05_General_Conclusion

Target length: maximum 1 page.

#### 05.01 General Conclusion

Figures/tables before writing: none.

Prompt:

```text
Write the general conclusion for the thesis in English, maximum one page. Summarize the problem, method, implementation, and main results. Mention that the project produced a local TinyML KWS prototype for Algerian Darja smart-home commands using Edge Impulse BCResNet-v2 on Heltec LoRa32 V2 with INMP441. Include the validated results: 94.8% validation accuracy and weighted F1 score 0.95, plus the live firmware demonstrating VAD-triggered inference, OLED display, serial metrics, and GPIO action. Explain whether objectives were achieved, then list limitations and future work: more speakers, more noise conditions, relay integration, power measurement, improved VAD/continuous inference, and broader command vocabulary. Do not introduce new references or new results in the conclusion.
```

---

### 06_Bibliography

#### 06.01 Build The Bibliography

Figures/tables before writing: none.

Prompt:

```text
Create a numbered bibliography in the format required by a technical PFE thesis. Use only the references provided in this thesis guide. Include author names, title, source or publisher, year, pages or DOI/URL when available. Sort by order of appearance in the thesis. Do not include uncited references.
```

---

### 07_Appendices

#### 07.01 Appendix A - Dataset Documentation

Figures/tables before writing:

- Dataset folder tree.
- Table of command labels.

Prompt:

```text
Write Appendix A, "Dataset Documentation". Document the dataset folder structure, speaker naming scheme, command labels, file format, number of files, train/test split, noise dataset, and quality-control checks. Use local facts only: 100 speakers, 16 commands, 3 recordings per speaker-command pair, 4,800 command WAV files, 300 noise WAV files, 4,416 training WAV files and 384 testing WAV files in the local Edge Impulse dataset split. Include a note that personal speaker identities should not be exposed in the thesis.
```

#### 07.02 Appendix B - Firmware And PlatformIO Configuration

Figures/tables before writing:

- Short code excerpts only.

Prompt:

```text
Write Appendix B, "Firmware and PlatformIO Configuration". Summarize the important configuration files and code excerpts: `platformio.ini`, `platformio_edge_impulse.py`, I2S pin definitions, VAD constants, Edge Impulse classifier call, OLED display output, and GPIO action mapping. Keep code excerpts short and explain their role. Do not paste the full generated Edge Impulse SDK or compiled model arrays.
```

#### 07.03 Appendix C - Experiment Logs

Figures/tables before writing:

- Serial monitor logs.
- Build logs if available.

Prompt:

```text
Write Appendix C, "Experiment Logs". Present selected serial monitor startup logs, inference logs, benchmark rows, and build command outputs that verify the implementation. Explain each log briefly. Use placeholders where the student still needs to paste raw logs. Do not include unrelated build noise or full generated files.
```

---

## 4. Reference Map For Prompts

Use these IDs inside section prompts. Convert them to your final numeric bibliography order after the manuscript is written.

| ID  | Reference                                                                                                                                                                                                                                                                                                                                |
| --- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| R1  | University thesis guide, `Guide de l'etudiant memoire.docx`, local university document.                                                                                                                                                                                                                                                  |
| R2  | MERAZGA Ammar, "Commande vocale locale en dialecte algerien pour smart home via TinyML", PFE subject proposal, local PDF.                                                                                                                                                                                                                |
| R3  | P. Warden, "Speech Commands: A Dataset for Limited-Vocabulary Speech Recognition", arXiv:1804.03209, 2018. https://arxiv.org/abs/1804.03209                                                                                                                                                                                              |
| R4  | Y. Zhang, N. Suda, L. Lai, and V. Chandra, "Hello Edge: Keyword Spotting on Microcontrollers", arXiv:1711.07128, 2017/2018. https://arxiv.org/abs/1711.07128                                                                                                                                                                             |
| R5  | B. Kim, S. Chang, J. Lee, and D. Sung, "Broadcasted Residual Learning for Efficient Keyword Spotting", INTERSPEECH 2021, arXiv:2106.04140. https://arxiv.org/abs/2106.04140                                                                                                                                                              |
| R6  | R. Tang and J. Lin, "Deep Residual Learning for Small-Footprint Keyword Spotting", ICASSP 2018, arXiv:1710.10361. https://arxiv.org/abs/1710.10361                                                                                                                                                                                       |
| R7  | P. M. Sorensen, B. Epp, and T. May, "A depthwise separable convolutional neural network for keyword spotting on an embedded system", EURASIP Journal on Audio, Speech, and Music Processing, 2020. https://doi.org/10.1186/s13636-020-00176-2                                                                                            |
| R8  | Edge Impulse Documentation, "Audio MFCC", accessed 2026-05-18. https://docs.edgeimpulse.com/studio/projects/processing-blocks/blocks/audio-mfcc                                                                                                                                                                                          |
| R9  | Edge Impulse Documentation, "EON Compiler", accessed 2026-05-18. https://docs.edgeimpulse.com/studio/projects/deployment/eon-compiler                                                                                                                                                                                                    |
| R10 | S. Hymel et al., "Edge Impulse: An MLOps Platform for Tiny Machine Learning", MLSys 2023. https://proceedings.mlsys.org/paper_files/paper/2023/file/49fe55f5e9574714dda575bfb2177662-Paper-mlsys2023.pdf                                                                                                                                 |
| R11 | Google AI Edge, "LiteRT for Microcontrollers", official documentation, last updated 2024-08-30, accessed 2026-05-18. https://ai.google.dev/edge/litert/microcontrollers/overview                                                                                                                                                         |
| R12 | Heltec Automation, "WiFi LoRa 32(V2)", official product page, accessed 2026-05-18. https://heltec.org/project/wifi-lora-32v2/                                                                                                                                                                                                            |
| R13 | Reco audio recorder, Flathub/GitHub project page, accessed 2026-05-18. https://flathub.org/en/apps/com.github.ryonakano.reco                                                                                                                                                                                                             |
| R14 | M. Gonzalez, S. Gutierrez, R. Espinosa, and H. Ponce, "Deploying Real-Time Speech Recognition on ESP32 Using TinyML and Edge Impulse", COMIA 2025, DOI: 10.1007/978-3-031-97907-1_17. https://scripta.up.edu.mx/handle/20.500.12552/12541                                                                                                |
| R15 | L. Jussinmaki, "Bringing Edge AI to low-power nRF and STM microcontrollers", Master of Science thesis, University of Turku, 2025. https://www.utupub.fi/handle/10024/182678                                                                                                                                                              |
| R16 | Edge Impulse Documentation, "Keyword spotting", accessed 2026-05-18. https://docs.edgeimpulse.com/tutorials/end-to-end/keyword-spotting                                                                                                                                                                                                  |
| R17 | F. Z. Besdouri, I. Zribi, and L. H. Belguith, "Arabic Automatic Speech Recognition: Challenges and Progress", Speech Communication, 2024. https://doi.org/10.1016/j.specom.2024.103110                                                                                                                                                   |
| R18 | M. A. Menacer et al., "Development of the Arabic Loria Automatic Speech Recognition system (ALASR) and its evaluation for Algerian dialect", Procedia Computer Science, 117, 2017, pp. 81-88. https://doi.org/10.1016/j.procs.2017.10.096                                                                                                |
| R19 | H. E. O. Lachemat et al., "CAFE A Novel Code switching Dataset for Algerian Dialect French and English", arXiv:2411.13424, 2024. https://arxiv.org/abs/2411.13424                                                                                                                                                                        |
| R20 | G. Droua-Hamdani, S. A. Selouani, and M. Boudraa, "Algerian Arabic Speech Database (ALGASD): Corpus design and automatic speech recognition application", Arabian Journal for Science and Engineering, 2010.                                                                                                                             |
| R21 | S. B. Davis and P. Mermelstein, "Comparison of parametric representations for monosyllabic word recognition in continuously spoken sentences", IEEE Transactions on Acoustics, Speech, and Signal Processing, 28(4), 1980, pp. 357-366.                                                                                                  |
| R22 | Espressif Systems, "ESP-NOW", ESP-IDF Programming Guide, official documentation, accessed 2026-05-21. https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_now.html                                                                                                                                     |
| R23 | S. Russell and P. Norvig, "Artificial Intelligence: A Modern Approach", 4th edition, Pearson, 2021.                                                                                                                                                                                                                                      |
| R24 | I. Goodfellow, Y. Bengio, and A. Courville, "Deep Learning", MIT Press, 2016. https://www.deeplearningbook.org/                                                                                                                                                                                                                          |
| R25 | B. Kim, S. Chang, J. Lee, and D. Sung, "Broadcasted Residual Learning for Efficient Keyword Spotting", INTERSPEECH 2021. [https://arxiv.org/pdf/2106.04140](https://arxiv.org/pdf/2106.04140)                                                                                                                                            |
| R26 | Jacob Huckelberry, Yuke Zhang, Allison Sansone, James Mickens, P. BeerelV. Reddi. TinyML Security: Exploring Vulnerabilities in Resource-Constrained Machine Learning Systems. https://www.semanticscholar.org/paper/TinyML-Security%3A-Exploring-Vulnerabilities-in-Huckelberry-Zhang/c21ced2d48b7ab655d0d5dfafd8a3a7e9a30183d/figure/0 |
| R27 | A. Chaudhary, S. Kopparapu, and M. K. Nandwana, "No Word Left Behind: Mitigating Prefix Bias in Open-Vocabulary Keyword Spotting", ICASSP 2026, arXiv:2602.08930. https://arxiv.org/abs/2602.08930 |

---

## 5. Quality Checklist Before Final Writing

- Every technical claim has a reference or a project artifact.
- Every result value comes from an image, log, metadata file, or measured table.
- Chapter 1 starts with AI/ML/TinyML foundations, then applications, then speech/KWS theory and related work; it does not contain implementation results.
- Chapter 2 is design and methodology, not final results.
- Chapter 3 contains implementation details, results, comparison, challenges, and limitations.
- Figures are introduced before or near where they appear.
- Captions are descriptive and numbered.
- No full generated Edge Impulse source files are pasted into the main body.
- The conclusion does not introduce new results.
- Abstracts are written after the final results are stable.
