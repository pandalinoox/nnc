# Network

`network` ties a list of layers together into a feed-forward neural network: it connects each layer to the previous one, allocates every buffer, and frees them again. Layers themselves, and how to describe them, are documented in [`layer.md`](layer.md). Forward propagation is not implemented yet.

## Overview

A network is an ordered list of fully connected layers:

1. `layers[0]` is the input layer. It only has an output buffer holding the input values.
2. Every later layer has a weight matrix, a bias vector and an output buffer.
3. Each layer's `in_size` is the previous layer's `out_size`; `create_network` fills it in.

The caller describes the layers with `create_input_layer` and `create_layer` (see [`layer.md`](layer.md)), puts them in an array, and passes the array to `create_network`. `destroy_network` releases the buffers.

## Error Handling

Functions that can fail return `NULL` and set `errno`. There is no status enum.

| `errno` | When |
| --- | --- |
| `EINVAL` | `num_layers < 2`, `layers` is `NULL`, or any layer has `out_size == 0` |
| `EOVERFLOW` | a weight matrix (`out_size * in_size * sizeof(float)`) does not fit in `size_t` |
| `ENOMEM` | an allocation failed |

On success `errno` is left unchanged. On failure everything already allocated is freed. Validation errors leave the caller's `layers` array untouched; allocation errors reset all buffer pointers to `NULL`.

A layer that failed in `create_input_layer` or `create_layer` is zeroed (`out_size == 0`), so passing it to `create_network` is reported as `EINVAL` here as well. The network repeats the size check on purpose, because layers can also be built by hand.

## API

### `network_t`

```c
typedef struct {
  size_t num_layers;
  layer_t *layers;
} network_t;
```

`layers[0]` is the input layer and `layers[num_layers - 1]` the output layer. The `layers` array belongs to the caller, is not copied, and must outlive the network. The network owns the buffers inside each layer and the `network_t` itself.

### `create_network`

```c
network_t *create_network(size_t num_layers, layer_t *layers);
```

Validates the layers, sets each layer's `in_size` and `input`, and allocates zero-initialised `output`, `weights` and `biases` (the input layer only gets `output`). Returns `NULL` and sets `errno` on failure (see Error Handling).

### `destroy_network`

```c
void destroy_network(network_t *network);
```

Frees every layer's `output`, `weights` and `biases`, sets them to `NULL`, and frees the network struct. Does not free the caller's `layers` array. Safe to call with `NULL`. The network must not be used afterwards.

## Usage

```c
layer_t layers[3] = {
    create_input_layer(784),
    create_layer((layer_config_t){.out_size = 128, .activation = RELU}),
    create_layer((layer_config_t){.out_size = 10, .activation = SIGMOID}),
};

network_t *network = create_network(3, layers);
if (!network) {
  perror("create_network");
  return 1;
}

/* ... use network->layers[i].output / weights / biases ... */

destroy_network(network);
```

## Internal Design

`create_network` works in three passes so cleanup is always simple:

1. **Validate.** Check every `out_size` and the weight-matrix size. Nothing has been allocated or modified yet, so errors return immediately.
2. **Initialise.** Allocate the `network_t`, set `in_size` from the previous layer and clear all buffer pointers, so `destroy_network` can free a half-built network.
3. **Allocate.** For each layer allocate `output`; for layers after the first also `weights` and `biases`, and link `input` to the previous output. On any failure call `destroy_network` and return `NULL` with `ENOMEM`.

The input layer gets no weights or biases, which also avoids a zero-sized `calloc`, whose result is implementation-defined.

## Implementation Structure

```text
create_network
        │
        ├── validate layers (EINVAL, EOVERFLOW)
        ├── calloc network_t              (ENOMEM)
        ├── wire in_size, clear pointers
        └── allocate output / weights / biases per layer
                └── destroy_network on failure

destroy_network
        └── free output, weights, biases of every layer
```

## Testing

`tests/test_network.c` (Criterion) checks:

- `errno == EINVAL` and a `NULL` result for a `NULL` layers array, zero or one layer, and a zero-sized input, hidden or output layer.
- A valid network leaves `errno` unchanged.
- `in_size` wiring, `input` links, allocated buffers, and that the input layer has no weights or biases.
- Buffers start zeroed.
- `destroy_network(NULL)` is safe, and destroying a network `NULL`s the layer buffers.

Layer construction is tested separately in `tests/test_layer.c` (see [`layer.md`](layer.md)).

## Design Notes

- There is no forward pass yet. `layer_t.input` is already linked so it can read the previous layer's output directly.
- Weights are zero-initialised. Random initialisation belongs with training.
- Activation functions are covered in [`layer.md`](layer.md) and the activation documentation to be added later.
- The `ENOMEM` path is not covered by the tests; it would need an allocator-failure shim.
