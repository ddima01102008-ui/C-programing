/*
 * Home Task 4, Advanced Task 1: rotate an N x N matrix 90 degrees clockwise
 * in place, without a second array.
 *
 * Build: gcc -std=c11 -Wall -Wextra -o task1_rotate task1_rotate.c
 * Self-test: gcc -std=c11 -Wall -Wextra -DTEST -o task1_test task1_rotate.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* A macro, not a const int: in C a const int array size would make a VLA. */
#define N 4

/* Print the matrix row by row, every number in a 3-character column. */
void print_matrix(int a[N][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%3d", a[i][j]);
        }
        printf("\n");
    }
}

/*
 * Rotate 90 degrees clockwise in place:
 * 1) transpose (swap a[i][j] and a[j][i] above the main diagonal),
 * 2) reverse every row.
 * Only a few scalar variables are used.
 */
void rotate_in_place(int a[N][N])
{
    int i, j, tmp;

    /* Step 1: transpose. */
    for (i = 0; i < N; i++) {
        for (j = i + 1; j < N; j++) {
            tmp = a[i][j];
            a[i][j] = a[j][i];
            a[j][i] = tmp;
        }
    }

    /* Step 2: reverse each row. */
    for (i = 0; i < N; i++) {
        for (j = 0; j < N / 2; j++) {
            tmp = a[i][j];
            a[i][j] = a[i][N - 1 - j];
            a[i][N - 1 - j] = tmp;
        }
    }
}

#ifdef TEST
/* Check the rotation on a known matrix; return 0 on success. */
static int self_test(void)
{
    int m[N][N] = {
        { 0,  1,  2,  3},
        {10, 11, 12, 13},
        {20, 21, 22, 23},
        {30, 31, 32, 33}
    };
    const int expected[N][N] = {
        {30, 20, 10, 0},
        {31, 21, 11, 1},
        {32, 22, 12, 2},
        {33, 23, 13, 3}
    };
    int i, j;

    rotate_in_place(m);
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (m[i][j] != expected[i][j]) {
                printf("TEST FAILED at [%d][%d]: got %d, expected %d\n",
                       i, j, m[i][j], expected[i][j]);
                return 1;
            }
        }
    }
    printf("TEST PASSED\n");
    print_matrix(m);
    return 0;
}
#endif

int main(void)
{
    int arr[N][N];
    int i, j;

#ifdef TEST
    return self_test();
#endif

    srand((unsigned)time(NULL));

    /* Fill the matrix with random numbers from 0 to 99. */
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            arr[i][j] = rand() % 100;
        }
    }

    printf("2D Array elements:\n");
    print_matrix(arr);

    rotate_in_place(arr);

    printf("\n2D Array elements after rotation (90° clockwise):\n");
    print_matrix(arr);

    printf("\nComplexity analysis:\n");
    printf("  Time:  O(N^2) - the transpose visits ~N^2/2 elements and the row\n");
    printf("         reversal makes N^2/2 swaps.\n");
    printf("  Space: O(1)   - the rotation is done in place; only one temporary\n");
    printf("         variable is used for the swap.\n");

    return 0;
}

/*
 * Complexity analysis
 * -------------------
 * Time:  O(N^2). The transpose visits about N^2/2 elements (those above the
 *        main diagonal), and reversing the rows makes N^2/2 swaps
 *        (N rows x N/2 swaps each). Together that is O(N^2).
 * Space: O(1). The rotation is done in place: besides the matrix itself only
 *        a few scalar variables are used (loop indices and one temporary
 *        variable for the swap).
 */
