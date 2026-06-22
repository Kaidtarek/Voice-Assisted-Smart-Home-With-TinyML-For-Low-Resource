from os.path import join

Import("env")

project_dir = env.subst("$PROJECT_DIR")

# Root of the Edge Impulse C++ library export (v2).
# All v2 SDK headers use the "edge-impulse-sdk/..." prefix, so a single
# root include path is enough.
ei_dir = join(project_dir, "lib", "BCResNet")

env.Append(CPPPATH=[
    ei_dir,                                   # covers edge-impulse-sdk/...
    join(ei_dir, "model-parameters"),          # model_metadata.h etc.
    # ESP-NN internal headers that use un-prefixed includes
    join(ei_dir, "edge-impulse-sdk", "porting", "espressif", "ESP-NN", "include"),
    join(ei_dir, "edge-impulse-sdk", "porting", "espressif", "ESP-NN", "src", "common"),
    # esp-dsp internal headers
    join(ei_dir, "edge-impulse-sdk", "porting", "espressif", "esp-dsp", "modules", "common", "include"),
    join(ei_dir, "edge-impulse-sdk", "porting", "espressif", "esp-dsp", "modules", "fft", "include"),
])

edge_impulse_sources = [
    "+<tflite-model/tflite_learn_996691_5_compiled.cpp>",
    "+<edge-impulse-sdk/porting/arduino/ei_classifier_porting.cpp>",
    "+<edge-impulse-sdk/dsp/memory.cpp>",
    "+<edge-impulse-sdk/dsp/kissfft/kiss_fft.cpp>",
    "+<edge-impulse-sdk/dsp/kissfft/kiss_fftr.cpp>",
    # ESP-NN optimised kernels (ANSI fallback + Xtensa-optimised)
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/activation_functions/esp_nn_relu_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/basic_math/esp_nn_add_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/basic_math/esp_nn_mul_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/convolution/esp_nn_conv_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/convolution/esp_nn_conv_opt.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/convolution/esp_nn_depthwise_conv_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/convolution/esp_nn_depthwise_conv_opt.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/fully_connected/esp_nn_fully_connected_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/pooling/esp_nn_avg_pool_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/pooling/esp_nn_max_pool_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/softmax/esp_nn_softmax_ansi.c>",
    "+<edge-impulse-sdk/porting/espressif/ESP-NN/src/softmax/esp_nn_softmax_opt.c>",
    # esp-dsp FFT
    "+<edge-impulse-sdk/porting/espressif/esp-dsp/modules/common/misc/dsps_pwroftwo.cpp>",
    "+<edge-impulse-sdk/porting/espressif/esp-dsp/modules/fft/float/dsps_fft2r_bitrev_tables_fc32.c>",
    "+<edge-impulse-sdk/porting/espressif/esp-dsp/modules/fft/float/dsps_fft2r_fc32_ae32.c>",
    "+<edge-impulse-sdk/porting/espressif/esp-dsp/modules/fft/float/dsps_fft2r_fc32_ae32_.S>",
    "+<edge-impulse-sdk/porting/espressif/esp-dsp/modules/fft/float/dsps_fft2r_fc32_ansi.c>",
    # TFLite core & kernels
    "+<edge-impulse-sdk/tensorflow/lite/core/api/common.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/kernels/internal/portable_tensor_utils.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/kernels/internal/quantization_util.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/kernels/internal/reference_portable_tensor_utils.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/kernels/internal/tensor_utils.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/kernels/kernel_util_lite.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/memory_helpers.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/micro_allocator.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/micro_context.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/micro_log.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/micro_utils.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/add.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/add_common.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/conv.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/conv_common.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/fully_connected.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/fully_connected_common.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/kernel_util_micro.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/micro_tensor_utils.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/pad.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/reduce.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/reduce_common.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/reshape.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/softmax.cc>",
    "+<edge-impulse-sdk/tensorflow/lite/micro/kernels/softmax_common.cc>",
]

env.BuildSources(join("$BUILD_DIR", "edge_impulse"), ei_dir, edge_impulse_sources)
