#include "nnc/matmul.h"

#include <omp.h>

void nnc_matmul(const nnc_matmul_args *matmul_args) {
  const float *left_matrix_data = matmul_args->left_matrix_data;
  const float *right_matrix_data = matmul_args->right_matrix_data;
  float *output_matrix_data = matmul_args->output_matrix_data;
  const size_t left_row_count = matmul_args->left_row_count;
  const size_t shared_inner_count = matmul_args->shared_inner_count;
  const size_t right_column_count = matmul_args->right_column_count;

#pragma omp parallel for
  for (size_t output_row_index = 0; output_row_index < left_row_count;
       output_row_index++) {
    for (size_t output_column_index = 0;
         output_column_index < right_column_count; output_column_index++) {
      float running_sum_value = 0.0F;
      for (size_t shared_inner_index = 0;
           shared_inner_index < shared_inner_count; shared_inner_index++) {
        const size_t left_flat_index =
            (output_row_index * shared_inner_count) + shared_inner_index;
        const size_t right_flat_index =
            (shared_inner_index * right_column_count) + output_column_index;
        running_sum_value += left_matrix_data[left_flat_index] *
                             right_matrix_data[right_flat_index];
      }
      const size_t output_flat_index =
          (output_row_index * right_column_count) + output_column_index;
      output_matrix_data[output_flat_index] = running_sum_value;
    }
  }
}

int nnc_matmul_max_threads(void) { return omp_get_max_threads(); }
