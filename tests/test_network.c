#include "nnc/network.h"

#include <criterion/criterion.h>
#include <errno.h>
#include <stddef.h>

#define HIDDEN_SIZE 4
#define OUTPUT_SIZE 2
#define INPUT_SIZE 3

Test(network, null_layers_sets_einval) {
  errno = 0;

  cr_assert_null(create_network(2, NULL));
  cr_assert_eq(errno, EINVAL);
}

Test(network, zero_layers_sets_einval) {
  layer_t layers[2] = {
      create_input_layer(INPUT_SIZE),
      create_layer((layer_config_t){OUTPUT_SIZE, SIGMOID}),
  };
  errno = 0;

  cr_assert_null(create_network(0, layers));
  cr_assert_eq(errno, EINVAL);
}

Test(network, single_layer_sets_einval) {
  layer_t layers[1] = {create_input_layer(INPUT_SIZE)};
  errno = 0;

  cr_assert_null(create_network(1, layers));
  cr_assert_eq(errno, EINVAL);
}

Test(network, empty_input_layer_sets_einval) {
  layer_t layers[2] = {
      create_input_layer(0),
      create_layer((layer_config_t){OUTPUT_SIZE, SIGMOID}),
  };
  errno = 0;

  cr_assert_null(create_network(2, layers));
  cr_assert_eq(errno, EINVAL);
}

Test(network, empty_hidden_layer_sets_einval) {
  layer_t layers[3] = {
      create_input_layer(INPUT_SIZE),
      create_layer((layer_config_t){0, RELU}),
      create_layer((layer_config_t){OUTPUT_SIZE, SIGMOID}),
  };
  errno = 0;

  cr_assert_null(create_network(3, layers));
  cr_assert_eq(errno, EINVAL);
}

Test(network, empty_output_layer_sets_einval) {
  layer_t layers[2] = {
      create_input_layer(INPUT_SIZE),
      create_layer((layer_config_t){0, SIGMOID}),
  };
  errno = 0;

  cr_assert_null(create_network(2, layers));
  cr_assert_eq(errno, EINVAL);
}

Test(network, valid_network_leaves_errno_untouched) {
  layer_t layers[3] = {
      create_input_layer(INPUT_SIZE),
      create_layer((layer_config_t){HIDDEN_SIZE, RELU}),
      create_layer((layer_config_t){OUTPUT_SIZE, SIGMOID}),
  };
  errno = 0;

  network_t *network = create_network(3, layers);

  cr_assert_not_null(network);
  cr_assert_eq(errno, 0);
  cr_assert_eq(network->num_layers, 3);

  destroy_network(network);
}

Test(network, layers_are_wired_and_allocated) {
  layer_t layers[3] = {
      create_input_layer(INPUT_SIZE),
      create_layer((layer_config_t){HIDDEN_SIZE, RELU}),
      create_layer((layer_config_t){OUTPUT_SIZE, SIGMOID}),
  };

  network_t *network = create_network(3, layers);
  cr_assert_not_null(network);

  cr_assert_eq(layers[0].in_size, 0);
  cr_assert_eq(layers[1].in_size, INPUT_SIZE);
  cr_assert_eq(layers[2].in_size, HIDDEN_SIZE);

  cr_assert_not_null(layers[0].output);
  cr_assert_null(layers[0].weights);
  cr_assert_null(layers[0].biases);

  for (size_t i = 1; i < 3; i++) {
    cr_assert_not_null(layers[i].output);
    cr_assert_not_null(layers[i].weights);
    cr_assert_not_null(layers[i].biases);
    cr_assert_eq(layers[i].input, layers[i - 1].output);
  }

  destroy_network(network);
}

Test(network, buffers_start_zeroed) {
  layer_t layers[2] = {
      create_input_layer(INPUT_SIZE),
      create_layer((layer_config_t){OUTPUT_SIZE, SIGMOID}),
  };

  network_t *network = create_network(2, layers);
  cr_assert_not_null(network);

  for (size_t i = 0; i < OUTPUT_SIZE; i++) {
    cr_assert_float_eq(layers[1].output[i], 0.0F, 0.0F);
    cr_assert_float_eq(layers[1].biases[i], 0.0F, 0.0F);
  }
  for (size_t i = 0; i < (size_t)(OUTPUT_SIZE * INPUT_SIZE); i++) {
    cr_assert_float_eq(layers[1].weights[i], 0.0F, 0.0F);
  }

  destroy_network(network);
}

Test(network, destroy_null_is_safe) { destroy_network(NULL); }

Test(network, destroy_nulls_layer_buffers) {
  layer_t layers[2] = {
      create_input_layer(INPUT_SIZE),
      create_layer((layer_config_t){OUTPUT_SIZE, SIGMOID}),
  };

  network_t *network = create_network(2, layers);
  cr_assert_not_null(network);

  destroy_network(network);

  for (size_t i = 0; i < 2; i++) {
    cr_assert_null(layers[i].output);
    cr_assert_null(layers[i].weights);
    cr_assert_null(layers[i].biases);
  }
}
