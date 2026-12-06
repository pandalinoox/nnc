#pragma once

#include <stddef.h>

typedef struct nnc_matmul_args {
  const float *left_matrix_data;
  const float *right_matrix_data;
  float *output_matrix_data;
  size_t left_row_count;
  size_t shared_inner_count;
  size_t right_column_count;
} nnc_matmul_args;

void nnc_matmul(const nnc_matmul_args *matmul_args);

int nnc_matmul_max_threads(void);
