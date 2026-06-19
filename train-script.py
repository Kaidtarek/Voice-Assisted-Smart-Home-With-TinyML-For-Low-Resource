import tensorflow as tf
from tensorflow.keras import layers
import numpy as np

EPOCHS        = 120
LEARNING_RATE = 0.001
EPOCHS        = 120  
LEARNING_RATE = 0.001
LABEL_SMOOTHING = 0.05
N_FEATURES    = 13
frames        = input_length // N_FEATURES

def bc_block(x, filters, kernel_size, dilation_rate, reduction=4):
    shortcut = x
    xf = layers.Conv1D(filters // reduction, 1, use_bias=False)(x)
    xf = layers.BatchNormalization()(xf)
    xf = layers.ReLU()(xf)
    pad = dilation_rate * (kernel_size - 1)
    xt = layers.ZeroPadding1D((pad, 0))(x)
    xt = layers.Conv1D(filters // reduction, kernel_size,
                       dilation_rate=dilation_rate,
                       padding='valid', use_bias=False)(xt)
    xt = layers.BatchNormalization()(xt)
    xt = layers.ReLU()(xt)
    x = layers.Add()([xf, xt])
    x = layers.Conv1D(filters, 1, use_bias=False)(x)
    x = layers.BatchNormalization()(x)
    if shortcut.shape[-1] != filters:
        shortcut = layers.Conv1D(filters, 1, use_bias=False)(shortcut)
        shortcut = layers.BatchNormalization()(shortcut)
    x = layers.Add()([x, shortcut])
    x = layers.ReLU()(x)
    return x

inp = tf.keras.Input(shape=(input_length,), name='input')
x   = layers.Reshape((frames, N_FEATURES))(inp)

# Stem 
x = layers.Conv1D(24, 1, padding='same', use_bias=False)(x)  
x = layers.BatchNormalization()(x)
x = layers.ReLU()(x)

# blocks filters
x = bc_block(x, filters=24, kernel_size=9, dilation_rate=1)
x = bc_block(x, filters=32, kernel_size=9, dilation_rate=2)
x = bc_block(x, filters=32, kernel_size=9, dilation_rate=4)
x = bc_block(x, filters=48, kernel_size=9, dilation_rate=8)  
x = bc_block(x, filters=48, kernel_size=9, dilation_rate=1)  
x = bc_block(x, filters=48, kernel_size=9, dilation_rate=2)  

x   = layers.GlobalAveragePooling1D()(x)
x   = layers.Dropout(0.4)(x)
out = layers.Dense(classes, activation='softmax')(x)

model = tf.keras.Model(inp, out, name='BCResNet-v2')
model.summary()

model.compile(
    optimizer=tf.keras.optimizers.Adam(learning_rate=LEARNING_RATE),
    loss=tf.keras.losses.CategoricalCrossentropy(label_smoothing=LABEL_SMOOTHING),
    metrics=['accuracy']
)

train_dataset      = train_dataset.batch(32)
validation_dataset = validation_dataset.batch(32)

model.fit(
    train_dataset,
    epochs=EPOCHS,
    validation_data=validation_dataset,
    callbacks=callbacks + [
        tf.keras.callbacks.EarlyStopping(
            monitor='val_accuracy',
            patience=20,  
            restore_best_weights=True,
            verbose=1
        ),
        tf.keras.callbacks.ReduceLROnPlateau(
            monitor='val_loss',
            factor=0.5,
            patience=7,
            min_lr=1e-6,
            verbose=1
        )
    ],
    verbose=2
)