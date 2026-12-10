# Home task #5, Additional task — zero the rows and columns of zeros

A 10×10 `int` matrix is filled with random numbers in `[0..100]`. For every element that is 0,
its whole row and column become 0. The program prints the matrix before and after.

```
additional_zero_matrix/
├── include/matrix.h   # sizes, value range, declarations (extern "C" for gtest)
├── src/matrix.c       # init_matrix, print_matrix, zero_rows_cols
├── demo/demo.c        # main: one random run, one run with forced zeros
├── tests/tests.cpp    # gtest unit tests (10 tests)
├── Makefile
└── README.md
```

## Build and run

Same setup as the Practical (home-task-8): `gcc`, `g++`, `make`, googletest
(`sudo apt install libgtest-dev`) and `valgrind`, e.g. in WSL Ubuntu.

| Command         | What it does                                                   |
|-----------------|----------------------------------------------------------------|
| `make`          | builds `./zero_matrix` (demo) and `./test_zero_matrix` (tests) |
| `make run`      | runs the demo                                                  |
| `make test`     | runs the unit tests                                            |
| `make valgrind` | runs both binaries under `valgrind --leak-check=full`          |
| `make clean`    | removes the build files and binaries                           |

Flags: `-Wall -Wextra -Werror -std=c11 -g`, so the build has zero warnings.

## How it works

`zero_rows_cols()` makes two passes:

1. Read every element; for each 0 set `rows[i] = true` and `cols[j] = true`.
2. Set every cell with `rows[i] || cols[j]` to 0.

Zeroing during the first pass would be wrong: the new zeros would be found by the same scan and
wipe their rows and columns too, a cascade that can zero the whole matrix. The test
`NewZerosDoNotCascade` checks that one zero gives exactly `ROWS + COLS - 1` zeros.

**Demo.** A value in `[0..100]` is 0 with probability 1/101, so a random 10×10 matrix has no
zero about 37% of the time ((100/101)^100). The demo therefore makes two runs: a purely random
matrix, then a random matrix with zeros forced at (2, 3), (2, 7) (same row) and (9, 0)
(bottom-left corner).

## Complexity

Also in the comment above `zero_rows_cols()` in `src/matrix.c`. M = rows, N = columns (10 × 10).

- **Time O(M·N)**: each pass visits every element once.
- **Extra space O(M+N)**: the marker arrays `rows[M]` and `cols[N]`.
- **O(1)-space variant**: use row 0 and column 0 of the matrix as the markers
  (`matrix[i][0] = 0` marks row i, `matrix[0][j] = 0` marks column j), plus two flags that remember
  whether row 0 and column 0 had a zero of their own. Zero the inner cells from the markers, then
  row 0 and column 0 by their flags. Time stays O(M·N).

## Tests

`tests/tests.cpp` has 10 gtest tests. The fixture fills the matrix with unique non-zero values
and checks that exactly the expected rows and columns are zero and every other cell is unchanged:

- no zeros (matrix unchanged), one zero, no cascade (exactly `ROWS + COLS - 1` zeros),
  several zeros in the same row, several in the same column, zero in the top-left and in the
  bottom-right corner, zeros in different rows and columns;
- `init_matrix` stays in `[0, 100]`; `print_matrix` prints `ROWS` lines of `COLS × 4` characters.

Like the Practical, `tests.cpp` has its own `main()` that prints `All tests passed successfully.`
