#ifndef MATRIX_H
#define MATRIX_H

#ifdef __cplusplus
extern "C" {
#endif

/* Matrix size and the range of the random values. */
#define ROWS 10
#define COLS 10
#define MIN_VALUE 0
#define MAX_VALUE 100

/* Width of one printed cell: fits MAX_VALUE plus a separating space. */
#define CELL_WIDTH 4

/* Fills the matrix with random numbers in [MIN_VALUE, MAX_VALUE].
   The caller seeds rand() with srand(). */
void init_matrix(int matrix[ROWS][COLS]);

/* Prints the matrix, one row per line, every cell CELL_WIDTH characters wide. */
void print_matrix(int matrix[ROWS][COLS]);

/* For every element that is 0, sets its whole row and column to 0.
   Only the zeros present before the call count: zeros written by this
   function do not spread further. */
void zero_rows_cols(int matrix[ROWS][COLS]);

#ifdef __cplusplus
}
#endif

#endif /* MATRIX_H */
