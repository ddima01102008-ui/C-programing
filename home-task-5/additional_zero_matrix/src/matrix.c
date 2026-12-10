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
 * Складність (M = ROWS, N = COLS, тут 10 x 10):
 *   час O(M*N): прохід 1 читає кожен елемент один раз, прохід 2 записує
 *   кожен елемент один раз.
 *   додаткова пам'ять O(M+N): два масиви-позначки rows[M] і cols[N].
 */
void zero_rows_cols(int matrix[ROWS][COLS])
{
    bool rows[ROWS] = {false};
    bool cols[COLS] = {false};

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (matrix[i][j] == 0) {
                rows[i] = true;
                cols[j] = true;
            }
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rows[i] || cols[j]) {
                matrix[i][j] = 0;
            }
        }
    }
}
