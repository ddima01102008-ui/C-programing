#ifndef MATRIX_H
#define MATRIX_H

#ifdef __cplusplus
extern "C" {
#endif

#define ROWS 10
#define COLS 10
#define MIN_VALUE 0
#define MAX_VALUE 100

#define CELL_WIDTH 4

void init_matrix(int matrix[ROWS][COLS]);

void print_matrix(int matrix[ROWS][COLS]);

void zero_rows_cols(int matrix[ROWS][COLS]);

#ifdef __cplusplus
}
#endif

#endif
