#include "nnc/layer.h"

#include <errno.h>

layer_t create_input_layer(size_t size) {
  layer_t layer = {0};

  if (size == 0) {
    errno = EINVAL;
    return layer;
  }

  layer.out_size = size;

  return layer;
}

layer_t create_layer(layer_config_t config) {
  layer_t layer = {0};

  if (config.out_size == 0) {
    errno = EINVAL;
    return layer;
  }

  layer.out_size = config.out_size;
  layer.activation = config.activation;

  return layer;
}
