#include "nnc/layer.h"

#include <criterion/criterion.h>
#include <errno.h>
#include <stddef.h>

#define LAYER_SIZE 8

Test(layer, input_layer_zero_size_sets_einval) {
  errno = 0;

  layer_t layer = create_input_layer(0);

  cr_assert_eq(errno, EINVAL);
  cr_assert_null(layer.input);
  cr_assert_null(layer.output);
  cr_assert_null(layer.weights);
  cr_assert_null(layer.biases);
  cr_assert_eq(layer.in_size, 0);
  cr_assert_eq(layer.out_size, 0);
}

Test(layer, input_layer_valid_size_leaves_errno_untouched) {
  errno = 0;

  layer_t layer = create_input_layer(LAYER_SIZE);

  cr_assert_eq(errno, 0);
  cr_assert_eq(layer.out_size, LAYER_SIZE);
}

Test(layer, input_layer_has_no_buffers_and_no_input_size) {
  layer_t layer = create_input_layer(LAYER_SIZE);

  cr_assert_null(layer.input);
  cr_assert_null(layer.output);
  cr_assert_null(layer.weights);
  cr_assert_null(layer.biases);
  cr_assert_eq(layer.in_size, 0);
}

Test(layer, layer_zero_size_sets_einval) {
  errno = 0;

  layer_t layer = create_layer((layer_config_t){0, RELU});

  cr_assert_eq(errno, EINVAL);
  cr_assert_null(layer.input);
  cr_assert_null(layer.output);
  cr_assert_null(layer.weights);
  cr_assert_null(layer.biases);
  cr_assert_eq(layer.in_size, 0);
  cr_assert_eq(layer.out_size, 0);
}

Test(layer, layer_valid_size_leaves_errno_untouched) {
  errno = 0;

  layer_t layer = create_layer((layer_config_t){LAYER_SIZE, SIGMOID});

  cr_assert_eq(errno, 0);
  cr_assert_eq(layer.out_size, LAYER_SIZE);
}

Test(layer, layer_stores_activation) {
  layer_t sigmoid = create_layer((layer_config_t){LAYER_SIZE, SIGMOID});
  layer_t relu = create_layer((layer_config_t){LAYER_SIZE, RELU});

  cr_assert_eq(sigmoid.activation, SIGMOID);
  cr_assert_eq(relu.activation, RELU);
}

Test(layer, layer_has_no_buffers_and_no_input_size) {
  layer_t layer = create_layer((layer_config_t){LAYER_SIZE, RELU});

  cr_assert_null(layer.input);
  cr_assert_null(layer.output);
  cr_assert_null(layer.weights);
  cr_assert_null(layer.biases);
  cr_assert_eq(layer.in_size, 0);
}

Test(layer, error_does_not_clear_existing_errno_on_success) {
  errno = ENOMEM;

  layer_t layer = create_layer((layer_config_t){LAYER_SIZE, RELU});

  cr_assert_eq(errno, ENOMEM);
  cr_assert_eq(layer.out_size, LAYER_SIZE);
}
