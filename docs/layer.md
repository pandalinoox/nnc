#  Layer

`layer` describes one fully connected layer of an `nnc` network: its size, its activation function and the buffers it will own. A layer is only a description until it is handed to `create_network`, which allocates its buffers and connects it to its neighbours (see [`network.md`](network.md)).

## Overview

- `create_input_layer` and `create_layer` fill in a `layer_t` and check that the size is valid.
- They allocate nothing. All pointers start as `NULL`.
- The activation function applied to a layer's output is selected with `activation_function_t`, documented separately in [`activation_func.md`](activation_func.md) (to be added).

Layer 0 of a network is built with `create_input_layer`; every other layer uses `create_layer`.

## Error Handling

The constructors return a `layer_t` by value, so errors are reported through `errno`:

| `errno` | When |
| --- | --- |
| `EINVAL` | `create_input_layer(0)`, or `create_layer` with `out_size == 0` |

On error the returned layer is fully zeroed (`out_size == 0`). On success `errno` is left unchanged, even if it was already set, so callers that want to check should set `errno = 0` first:

```c
errno = 0;
layer_t layer = create_layer((layer_config_t){.out_size = n, .activation = RELU});
if (errno != 0) {
  perror("create_layer");
}
```

Checking `layer.out_size == 0` also works. `create_network` rejects a zeroed layer with `EINVAL`, so an unchecked error does not turn into a bad network.

The activation function is stored as given and is not validated here.

## API

### `layer_t`

```c
typedef struct {
  float *input;
  float *output;
  float *weights;
  float *biases;

  size_t in_size;
  size_t out_size;

  activation_function_t activation;
} layer_t;
```

- `input` points at the previous layer's `output` (`NULL` for the input layer). Set by `create_network`.
- `output` has `out_size` floats. Allocated by `create_network`.
- `weights` has `out_size * in_size` floats, row-major, one row per output neuron (`NULL` for the input layer).
- `biases` has `out_size` floats (`NULL` for the input layer).
- `in_size` is the previous layer's `out_size`; 0 for the input layer. Set by `create_network`.
- `out_size` is the number of neurons in this layer. A value of 0 marks an invalid layer.
- `activation` is ignored on the input layer.

The struct is public so a layer array can live on the caller's stack.

### `layer_config_t`

```c
typedef struct {
  size_t out_size;
  activation_function_t activation;
} layer_config_t;
```

Configuration for a hidden or output layer. `out_size` must be greater than 0.

### `create_input_layer`

```c
layer_t create_input_layer(size_t size);
```

Describes the input layer with `size` values. Sets `EINVAL` and returns a zeroed layer if `size` is 0.

### `create_layer`

```c
layer_t create_layer(layer_config_t config);
```

Describes a hidden or output layer. `in_size` stays 0 until `create_network` sets it. Sets `EINVAL` and returns a zeroed layer if `config.out_size` is 0.

## Usage

```c
layer_t layers[3] = {
    create_input_layer(784),
    create_layer((layer_config_t){.out_size = 128, .activation = RELU}),
    create_layer((layer_config_t){.out_size = 10, .activation = SIGMOID}),
};
```

Pass the array to `create_network` to build the network.

## Internal Design

Both constructors start from `layer_t layer = {0}`, so every field has a defined value whether or not the size check passes. Returning that zeroed layer on error means later code never sees an uninitialised pointer, and `destroy_network` can always `free` the buffer pointers safely.

The size check lives here and is repeated in `create_network`: the constructors catch the mistake where it is made, and the network still protects itself against layers built by hand.

## Testing

`tests/test_layer.c` (Criterion) checks:

- `create_input_layer(0)` and `create_layer` with `out_size == 0` set `EINVAL` and return a zeroed layer.
- Valid sizes leave `errno` unchanged, including when it was already set.
- `out_size` and `activation` are stored.
- New layers have no buffers and `in_size == 0`.

## Design Notes

- `errno` is the only error channel because the constructors return a struct by value. If a status return becomes necessary, the constructors could take an out-parameter instead.
- `activation_function_t` is declared in `activation_func.h`; its implementation and documentation are not part of this change.
