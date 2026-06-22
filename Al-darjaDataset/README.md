
# Algerian Darja Keyword Spotting Dataset

> **📥 Download the Dataset:** Due to GitHub file size limits, the complete dataset (5,100+ audio files) is hosted externally.  
> [**Click here to download the dataset from Google Drive**](https://drive.google.com/drive/folders/1r0CIiDG6APiqc6Q4zKk_M6-Q0XlTIgkK?usp=sharing)

## 2.4 Dataset Collection Protocol Using Reco

Constructing a usable keyword spotting dataset for Algerian Darja required a purpose-built collection effort, since no existing public corpus covers the specific smart-home command vocabulary defined for this project. The collection protocol was designed to produce a dataset that is balanced across speakers and commands, consistent in audio format, and representative of realistic home-use conditions.

### 2.4.1 Recording Tool

Audio samples were collected using Reco, an open-source audio recording application available on Linux [R13]. Reco provides a straightforward graphical interface for capturing microphone input and saving recordings as WAV files with configurable format parameters. It performs no signal processing, feature extraction, or classification; its role in the pipeline is strictly to capture and save raw audio from the system microphone in a controlled and repeatable way. All recordings were made on a system running Fedora Linux, where Reco was used to produce individual WAV files for each speaker-command-repetition combination.

### 2.4.2 Collection Protocol

The target audio format for all command recordings was 16 kHz mono WAV, consistent with the input requirements of the Edge Impulse MFCC processing block and the live inference firmware. Each recording was intended to capture a single spoken command within a clip duration of two seconds, leaving a short natural silence before and after the spoken word or phrase to avoid clipping the onset or offset of the command.

![Figure 3.4: Recording the dataset using Reco software](./assets/Screenshot_2026-06-22_11-37-25.png)
*Figure 3.4: Recording the dataset using Reco software*

The protocol aimed for 100 speakers with a balanced gender distribution where practical given the availability of volunteer participants. Each speaker was asked to produce three separate recordings for each of the 16 command labels, yielding a target of 48 recordings per speaker. Speakers were instructed to produce each command at three different delivery speeds and volumes: once at a fast pace, once at a medium pace, and once slowly, in order to introduce natural variation in speech rate and intensity across the three repetitions of each label. Sessions were conducted across different indoor rooms with varying acoustic conditions, ranging from relatively quiet spaces to rooms with moderate background noise, so that the dataset reflects the acoustic diversity of realistic home environments rather than a single controlled recording setup.

Label consistency was enforced by organizing the recording session around the fixed vocabulary list. Each command label was presented to the speaker in sequence, and the corresponding recording was saved immediately under the correct label identifier. Checking was applied using python script after collection to verify that file durations, sampling format, and folder assignments were correct, and to identify and remove any recording that was substantially too short, clipped, or mislabeled.

### 2.4.3 Dataset Composition

The completed dataset contains recordings from 100 speakers across 16 command labels at 3 repetitions per speaker-command pair, producing 4,800 command audio files in total. A separate noise dataset of 300 WAV files was collected independently to provide training examples of non-command audio. The noise recordings capture a variety of background sounds representative of indoor home environments, including ambient room noise, appliance sounds, and incidental speech, giving the noise class sufficient acoustic diversity to support reliable rejection during live inference.

The full dataset was subsequently uploaded to Edge Impulse, where it was split into training and testing subsets and used as the basis for MFCC feature extraction and BCResNet model training, as described in the following subsections.

## 2.5 Dataset Preparation, Splitting, and Quality Control

Raw audio recordings collected from multiple speakers across different sessions cannot be fed directly into a training pipeline without a preparation stage. Inconsistencies in file format, label assignment, clip duration, or class distribution can silently degrade model performance or produce misleading evaluation metrics. The preparation stage described here transforms the raw collected files into a clean, verified, and correctly partitioned dataset ready for Edge Impulse feature generation and training.

### 2.5.1 Quality Control Checks

**Sampling Format:** The first check applied to the raw recordings concerns sampling format. All command files must conform to the 16 kHz mono WAV specification required by the Edge Impulse MFCC block and the live inference firmware [R8]. Files recorded at a different sample rate, in stereo, or in a compressed format must be resampled or converted before upload. Any file that cannot be read or that produces an error during format inspection is treated as corrupted and removed from the dataset.

**Clip Duration:** Clip duration is consistent across the entire dataset because Reco was configured to produce fixed-length 2-second recordings for every capture session. This eliminates the need for duration filtering or trimming, and ensures that every file matches the 2-second inference window used by the Edge Impulse MFCC block and the live firmware without any cropping or padding.

**Label Consistency:** Label consistency is verified by cross-referencing each file path against the expected speaker-command-repetition naming convention. A file placed in the wrong label folder, or named inconsistently with its intended class, would introduce noise into the training data that the model cannot recover from. The dataset inventory file `voice_dataset_report.csv` documents 1,600 speaker-command rows covering 100 speakers across 16 command labels, confirming that each speaker-command combination is accounted for in the record. With 3 repetitions per speaker-command pair, the expected total of 4,800 command audio files is consistent with this inventory.

**Class Balance:** Class balance is assessed across the 16 command labels. A well-balanced dataset ensures that the classifier is not biased toward high-frequency classes during training. Because the collection protocol assigned the same number of repetitions to every label for every speaker, the command class distribution is inherently uniform at 300 files per label, which removes the need for resampling or class weighting in the training configuration.

### 2.5.2 Dataset Splitting

The prepared dataset was split into training and testing subsets before upload to Edge Impulse. The local Edge Impulse dataset folder contains 4,416 training WAV files and 384 testing WAV files across the command classes. The separate noise dataset of 300 WAV files is distributed between the training and testing splits to ensure that the noise class is represented in both partitions.

The held-out test set serves a specific and important purpose in the evaluation methodology. During training, the model is exposed only to the training split, and the validation metrics reported by Edge Impulse reflect performance on data the model has seen in previous epochs. The test set, by contrast, contains files that were never used during any stage of training or hyperparameter adjustment, providing an estimate of how the model generalizes to genuinely unseen recordings [R10]. Reporting results on the test set alongside validation metrics gives a more honest account of model performance than validation accuracy alone.

The split ratio of approximately 92 percent training to 8 percent testing reflects the relatively modest size of the dataset. With 300 files per command class, reserving a larger test fraction would reduce the training data to a point where the model may underfit, particularly for a dialect-specific vocabulary with limited speaker diversity. The chosen split balances the need for sufficient training examples against the need for a meaningful held-out evaluation set.

### 2.5.3 Role of the Noise Class in Preparation

The 300 noise WAV files form a dedicated class in the dataset rather than being treated as augmentation or background mixing. This means the noise class participates in the split and is represented in both training and testing partitions, and the classifier is explicitly trained to assign a high score to the noise label when the input does not resemble any command. Treating noise as a first-class label is preferable to relying solely on a confidence threshold for rejection, because it gives the model a supervised signal for what non-command audio looks like in the MFCC feature space [R10]. The combination of a trained noise class and a runtime confidence threshold of 0.80 provides two independent layers of false-positive rejection in the deployed firmware.

## Directory Structure

```text
Al-darjaDataset
├── assets
│   └── Screenshot_2026-06-22_11-37-25.png
├── noise-folders
│   ├── noise-darija
│   ├── noise-silence
│   ├── noise-silence2
│   └── unknown-speech-en
└── voice_dataset
    ├── 042-female
    ├── 050-female
    ├── 10-male
    ├── 11-female
    ├── ... (100 distinct speakers)
    └── 9-male
```
