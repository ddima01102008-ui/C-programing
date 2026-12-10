#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "matrix.h"

#define FORCED_ZEROS 3
static const int forced_row[FORCED_ZEROS] = {2, 2, ROWS - 1};
static const int forced_col[FORCED_ZEROS] = {3, 7, 0};

static void run(const char *title, int matrix[ROWS][COLS])
{
    printf("=== %s ===\n", title);
    printf("Original matrix:\n");
    print_matrix(matrix);

    zero_rows_cols(matrix);

    printf("\nAfter zero_rows_cols():\n");
    print_matrix(matrix);
    printf("\n");
}

int main(void)
{
    int matrix[ROWS][COLS];

    srand((unsigned)time(NULL));

    init_matrix(matrix);
    run("Run 1: random matrix", matrix);

    init_matrix(matrix);
    printf("Forced zeros at (row, col):");
    for (int k = 0; k < FORCED_ZEROS; k++) {
        matrix[forced_row[k]][forced_col[k]] = 0;
        printf(" (%d, %d)", forced_row[k], forced_col[k]);
    }
    printf("\n");
    run("Run 2: random matrix with forced zeros", matrix);

    return 0;
}
