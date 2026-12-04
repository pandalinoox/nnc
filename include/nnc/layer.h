#pragma once

#include "nnc/activation_func.h"

#include <stddef.h>

/*
 * @brief A single fully connected layer.
 *
 * Layer 0 of a network is the input layer: it has an output buffer but no
 * weights or biases. Every later layer owns weights (out_size x in_size,
 * row-major, one row per output neuron), biases (out_size) and an output
 * buffer (out_size).
 *
 * The buffers are allocated by create_network and released by
 * destroy_network. Layers built by create_input_layer / create_layer start
 * with every pointer set to NULL. The struct is public so a layer array can
 * live on the caller's stack.
 */
typedef struct {
  float *input;
  float *output;
  float *weights;
  float *biases;

  size_t in_size;
  size_t out_size;

  activation_function_t activation;
} layer_t;

/*
 * @brief Configuration for a non-input layer.
 */
typedef struct {
  size_t out_size;
  activation_function_t activation;
} layer_config_t;

/*
 * @brief Describes the input layer of a network.
 *
 * Only fills in the description and allocates nothing. If size is 0 the
 * layer is invalid: errno is set to EINVAL and a fully zeroed layer
 * (out_size 0) is returned. On success errno is left unchanged.
 *
 * Callers that want to catch the error here can set errno to 0 before the
 * call and check it, or check out_size == 0 afterwards. create_network
 * rejects an invalid layer too.
 *
 * Errors:
 *   EINVAL    size is 0.
 *
 * @param size Number of input values; must be greater than 0.
 * @return Layer description with all pointers NULL and in_size 0, or a zeroed
 *         layer on error.
 */
layer_t create_input_layer(size_t size);

/*
 * @brief Describes a hidden or output layer.
 *
 * Only fills in the description and allocates nothing. in_size is set later
 * by create_network from the previous layer. If config.out_size is 0 the layer
 * is invalid: errno is set to EINVAL and a fully zeroed layer (out_size 0) is
 * returned. On success errno is left unchanged.
 *
 * The activation function is stored as given and not validated here.
 *
 * Errors:
 *   EINVAL    config.out_size is 0.
 *
 * @param config Layer size and activation function.
 * @return Layer description with all pointers NULL and in_size 0, or a zeroed
 *         layer on error.
 */
layer_t create_layer(layer_config_t config);
