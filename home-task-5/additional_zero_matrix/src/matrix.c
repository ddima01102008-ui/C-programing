#include "matrix.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void init_matrix(int matrix[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE + 1);
        }
    }
}

void print_matrix(int matrix[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%*d", CELL_WIDTH, matrix[i][j]);
        }
        printf("\n");
    }
}

/*
 * Complexity (M = ROWS, N = COLS, here 10 x 10):
 *   time  O(M*N): pass 1 reads every element once, pass 2 writes every element once.
 *   extra space O(M+N): the two marker arrays rows[M] and cols[N].
 *
 * Why two passes: zeroing a row while still scanning would create new zeros,
 * and the scan would then wipe their rows and columns too (a cascade that
 * could zero the whole matrix). So pass 1 only records the rows and columns
 * holding an original zero, and pass 2 zeroes them.
 *
 * O(1)-space variant: use row 0 and column 0 of the matrix itself as the
 * markers (matrix[i][0] = 0 marks row i, matrix[0][j] = 0 marks column j).
 * Two extra bool flags remember whether row 0 and column 0 had a zero of
 * their own. Then zero the inner cells from the markers, and finally zero
 * row 0 and column 0 if their flags are set. Time stays O(M*N).
 */
void zero_rows_cols(int matrix[ROWS][COLS])
{
    bool rows[ROWS] = {false};
    bool cols[COLS] = {false};

    /* Pass 1: record which rows and columns contain a zero. */
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (matrix[i][j] == 0) {
                rows[i] = true;
                cols[j] = true;
            }
        }
    }

    /* Pass 2: zero every cell whose row or column was marked. */
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rows[i] || cols[j]) {
                matrix[i][j] = 0;
            }
        }
    }
}
