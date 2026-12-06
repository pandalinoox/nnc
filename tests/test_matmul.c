#include <criterion/criterion.h>
#include <stddef.h>

#include "nnc/matmul.h"

enum {
  IDENTITY_MATRIX_DIMENSION = 64,
};

static const float FLOAT_COMPARISON_TOLERANCE = 1e-5F;
static const float SOURCE_MATRIX_MULTIPLIER = 0.5F;

Test(matmul, small_known_result) {
  const float left_matrix_values[6] = {1.0F, 2.0F, 3.0F, 4.0F, 5.0F, 6.0F};
  const float right_matrix_values[6] = {7.0F, 8.0F, 9.0F, 10.0F, 11.0F, 12.0F};
  const float expected_result_values[4] = {58.0F, 64.0F, 139.0F, 154.0F};
  float actual_result_values[4] = {0.0F, 0.0F, 0.0F, 0.0F};

  const nnc_matmul_args matmul_args = {
      .left_matrix_data = left_matrix_values,
      .right_matrix_data = right_matrix_values,
      .output_matrix_data = actual_result_values,
      .left_row_count = 2,
      .shared_inner_count = 3,
      .right_column_count = 2,
  };
  nnc_matmul(&matmul_args);

  for (size_t result_value_index = 0; result_value_index < 4;
       result_value_index++) {
    cr_assert_float_eq(actual_result_values[result_value_index],
                       expected_result_values[result_value_index],
                       FLOAT_COMPARISON_TOLERANCE, "mismatch at index %zu",
                       result_value_index);
  }
}

Test(matmul, identity) {
  static float source_matrix_values[IDENTITY_MATRIX_DIMENSION *
                                    IDENTITY_MATRIX_DIMENSION];
  static float identity_matrix_values[IDENTITY_MATRIX_DIMENSION *
                                      IDENTITY_MATRIX_DIMENSION];
  static float actual_result_values[IDENTITY_MATRIX_DIMENSION *
                                    IDENTITY_MATRIX_DIMENSION];

  for (size_t matrix_row_index = 0;
       matrix_row_index < IDENTITY_MATRIX_DIMENSION; matrix_row_index++) {
    for (size_t matrix_column_index = 0;
         matrix_column_index < IDENTITY_MATRIX_DIMENSION;
         matrix_column_index++) {
      const size_t matrix_flat_index =
          (matrix_row_index * IDENTITY_MATRIX_DIMENSION) + matrix_column_index;
      source_matrix_values[matrix_flat_index] =
          (float)matrix_flat_index * SOURCE_MATRIX_MULTIPLIER;
      identity_matrix_values[matrix_flat_index] =
          (matrix_row_index == matrix_column_index) ? 1.0F : 0.0F;
    }
  }

  const nnc_matmul_args matmul_args = {
      .left_matrix_data = source_matrix_values,
      .right_matrix_data = identity_matrix_values,
      .output_matrix_data = actual_result_values,
      .left_row_count = IDENTITY_MATRIX_DIMENSION,
      .shared_inner_count = IDENTITY_MATRIX_DIMENSION,
      .right_column_count = IDENTITY_MATRIX_DIMENSION,
  };
  nnc_matmul(&matmul_args);

  for (size_t result_value_index = 0;
       result_value_index <
       (size_t)IDENTITY_MATRIX_DIMENSION * IDENTITY_MATRIX_DIMENSION;
       result_value_index++) {
    cr_assert_float_eq(actual_result_values[result_value_index],
                       source_matrix_values[result_value_index],
                       FLOAT_COMPARISON_TOLERANCE, "mismatch at index %zu",
                       result_value_index);
  }
}

Test(matmul, openmp_threads_available) {
  cr_assert_geq(nnc_matmul_max_threads(), 1);
}
