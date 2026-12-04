#pragma once

#include <stddef.h>

typedef enum activation_function_t {
  SIGMOID,
  RELU,
} activation_function_t;

void activate_layer(size_t output_layer_size, float *output_layer,
                    activation_function_t func);
