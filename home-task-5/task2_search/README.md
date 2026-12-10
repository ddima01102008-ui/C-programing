# Home task #5, Task 2 — bubble sort and iterative binary search

The program fills an array of 10 random integers (`srand(time(NULL))`), prints it, asks for a
value, sorts the array with bubble sort, finds the value with a loop-based binary search and
prints the sorted array and the result.

```
task2_search/
├── include/search.h   # declarations (extern "C" for gtest)
├── src/search.c       # fill_random, print_array, bubble_sort, binary_search_loop
├── demo/demo.c        # the program (main) + input validation
├── tests/tests.cpp    # gtest unit tests (25 tests)
├── Makefile
└── README.md
```

## Build and run

Same setup as the Practical (home-task-8): `gcc`, `g++`, `make`, googletest
(`sudo apt install libgtest-dev`) and `valgrind`, e.g. in WSL Ubuntu.

| Command         | What it does                                              |
|-----------------|-----------------------------------------------------------|
| `make`          | builds `./search` (program) and `./test_search` (tests)   |
| `make run`      | runs the program                                          |
| `make test`     | runs the unit tests                                       |
| `make valgrind` | runs both binaries under `valgrind --leak-check=full`     |
| `make clean`    | removes the build files and binaries                      |

Flags: `-Wall -Wextra -Werror -std=c11 -g`, so the build has zero warnings.
`make valgrind` waits for the value on stdin: type it, or use `echo 42 | make valgrind`.

## Functions

| Function | Behaviour |
|---|---|
| `fill_random(a, n, min, max)` | `n` random numbers in `[min, max]`. The caller seeds `rand()`. |
| `print_array(a, n)` | Elements separated by single spaces, then `\n`. |
| `bubble_sort(a, n)` | Ascending, in place. Each pass stops one element earlier; a pass without swaps ends the sort. |
| `binary_search_loop(a, n, value)` | `while` loop over the half-open range `[low, high)`, `mid = low + (high - low) / 2`. Returns the index or `NOT_FOUND` (-1). With duplicates, the index of any equal element. |

**Input validation.** `scanf("%31s")` reads one word, `strtol` must consume all of it and the
value must fit in `int`. `abc`, `12x`, `1.5` and `99999999999` are rejected with a message and
the question is asked again. End of input (Ctrl+D / Ctrl+Z) exits with code 1.

## Time complexity

Also at the top of `demo/demo.c`. `n` = number of elements (here 10).

| Step | Complexity |
|---|---|
| `bubble_sort`, worst and average case | **O(n²)**: up to n−1 passes of up to n−1 comparisons |
| `bubble_sort`, best case (already sorted) | **O(n)**: the first pass makes no swaps and the early-exit flag stops it |
| `binary_search_loop` | **O(log n)**: every step halves the range |
| Finding a value = sort + search | O(n²) + O(log n) = **O(n²)**, dominated by the sort |
| Extra space | **O(1)**: both functions work in place |

For a **single** search, sorting first does not pay off: a linear search over the unsorted
array is **O(n)**, cheaper than O(n²) + O(log n). Sort + binary search is worth it only when
the same array is searched many times (and with an O(n log n) sort rather than bubble sort).

## Tests

`tests/tests.cpp` has 25 gtest tests:

- `bubble_sort`: random arrays (compared with `std::sort`), already sorted, reverse-sorted,
  duplicates, all equal, negative numbers, `INT_MIN`/`INT_MAX`, single element, two elements,
  empty array.
- `binary_search_loop`: value at the first / middle / last position, every element of the array,
  missing value between elements, value smaller than the minimum and larger than the maximum
  (including `INT_MIN`/`INT_MAX`), duplicates (checks `a[idx] == value`), all equal, single element,
  empty array, and search after `bubble_sort` of a random array.
- `fill_random` stays in range; `print_array` output format.

Like the Practical, `tests.cpp` has its own `main()` that prints `All tests passed successfully.`
