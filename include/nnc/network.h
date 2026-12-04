#pragma once

#include "nnc/layer.h"

#include <stddef.h>

/*
 * @brief A feed-forward network: an ordered list of layers.
 *
 * layers[0] is the input layer and layers[num_layers - 1] the output layer.
 * The layers array is owned by the caller (it is not copied and not freed by
 * destroy_network); the buffers inside each layer are owned by the network.
 */
typedef struct {
  size_t num_layers;
  layer_t *layers;
} network_t;

/*
 * @brief Frees a network and the buffers of every layer.
 *
 * Releases output, weights and biases of all layers and the network struct
 * itself. The caller's layers array is left alone. Safe to call with NULL.
 * The network must not be used afterwards.
 *
 * @param network Network from create_network, or NULL.
 */
void destroy_network(network_t *network);

/*
 * @brief Builds a network from layer descriptions and allocates its buffers.
 *
 * Wires each layer's in_size to the previous layer's out_size, then
 * allocates zero-initialised output, weights and biases (the input layer only
 * gets an output buffer). The layers array must stay valid until
 * destroy_network is called.
 *
 * On failure returns NULL, sets errno and frees anything already allocated.
 *
 * Errors:
 *   EINVAL    num_layers < 2, layers is NULL, or any layer has out_size 0.
 *   ENOMEM    an allocation failed.
 *   EOVERFLOW a weight matrix is too large to allocate.
 *
 * @param num_layers Number of entries in layers (at least 2).
 * @param layers Layer descriptions; layers[0] comes from create_input_layer.
 * @return The new network, or NULL on error.
 */
network_t *create_network(size_t num_layers, layer_t *layers);
