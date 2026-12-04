#include "nnc/network.h"

#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

void destroy_network(network_t *network) {
  if (!network) {
    return;
  }

  if (network->layers) {
    for (size_t i = 0; i < network->num_layers; i++) {
      free(network->layers[i].output);
      free(network->layers[i].weights);
      free(network->layers[i].biases);

      network->layers[i].output = NULL;
      network->layers[i].weights = NULL;
      network->layers[i].biases = NULL;
    }
  }

  free(network);
}

network_t *create_network(size_t num_layers, layer_t *layers) {
  if (num_layers < 2 || !layers) {
    errno = EINVAL;
    return NULL;
  }

  for (size_t i = 0; i < num_layers; i++) {
    if (layers[i].out_size == 0) {
      errno = EINVAL;
      return NULL;
    }
    if (i > 0 && layers[i].out_size >
                     SIZE_MAX / sizeof(float) / layers[i - 1].out_size) {
      errno = EOVERFLOW;
      return NULL;
    }
  }

  network_t *network = calloc(1, sizeof(network_t));
  if (!network) {
    errno = ENOMEM;
    return NULL;
  }

  network->num_layers = num_layers;
  network->layers = layers;

  for (size_t i = 0; i < num_layers; i++) {
    layers[i].input = NULL;
    layers[i].output = NULL;
    layers[i].weights = NULL;
    layers[i].biases = NULL;
    layers[i].in_size = i == 0 ? 0 : layers[i - 1].out_size;
  }

  for (size_t i = 0; i < num_layers; i++) {
    layer_t *layer = &layers[i];

    layer->output = calloc(layer->out_size, sizeof(float));
    bool err_flag = layer->output != NULL;

    if (i > 0) {
      layer->input = layers[i - 1].output;
      layer->weights = calloc(layer->out_size * layer->in_size, sizeof(float));
      layer->biases = calloc(layer->out_size, sizeof(float));
      err_flag = ((err_flag && layer->weights && layer->biases) != 0);
    }

    if (!err_flag) {
      destroy_network(network);
      errno = ENOMEM;
      return NULL;
    }
  }

  return network;
}
