# Home task #8 — dynamic array (`Vector`) in C

A `std::vector`-like dynamic array of `int`. The data and all operations live in
one `struct`; methods are called through function pointers:
`vector->push_back(vector, 10)`.

```
home-task-8/
├── include/vector.h   # struct Vector + declarations (extern "C" for gtest)
├── src/vector.c       # implementation
├── demo/demo.c        # example usage (main)
├── tests/tests.cpp    # gtest unit tests (65 tests)
├── Makefile
└── README.md
```

## Build and run

Requires `gcc`, `g++`, `make`, googletest (`sudo apt install libgtest-dev`) and `valgrind`.

| Command         | What it does                                                   |
|-----------------|----------------------------------------------------------------|
| `make`          | builds `./c_vector` (demo) and `./test_c_vector` (tests)       |
| `make run`      | runs the demo                                                  |
| `make test`     | runs the unit tests                                            |
| `make valgrind` | runs both binaries under `valgrind --leak-check=full`; fails on any error |
| `make clean`    | removes the build files and binaries                           |

Flags: `-Wall -Wextra -Werror -std=c11 -g` (C) and `-std=c++17` (tests), so the build
has zero warnings.

## Task 1 — `Vector`

| Method | Behaviour |
|---|---|
| `create_vector(n)` | The only free function in Task 1. Allocates **capacity = 2·n** (1 for `n == 0`, so the vector is still usable) and sets every function pointer. `NULL` for `n < 0`, `n > INT_MAX/2` (2·n would overflow) or allocation failure. |
| `push_back` | Appends. Reallocates only when `size == capacity`, to `capacity · 2` (capped at `INT_MAX`). If `realloc` fails, the old data is kept and the value is not added. |
| `pop_back` | No-op on an empty vector. After removing, if `size <= capacity / 4` the capacity is halved (never below 1). |
| `get_size` / `get_capacity` | Return `size` / `capacity`. |
| `clear` | Frees the element memory, sets `data = NULL`, `size = 0`. **Capacity is not changed**: the next `push_back`/`insert` allocates `capacity` elements again. |
| `print` | Elements separated by single spaces, then `\n` (empty vector → just `\n`). |
| `destroy` | Frees the elements and the struct. |

**Shrink threshold, `<=` vs `<`.** The assignment says "less than a quarter" but its
example (capacity 20, size 5 → capacity 10) shrinks at *exactly* a quarter. The example
wins, so the check is `size <= capacity / 4`.

### Time complexity

**push_back: O(1) amortized, O(n) worst case.**
A push that fits in the free capacity writes one element: O(1). A push into a full vector
allocates a buffer twice as large and copies all `n` elements: O(n).
Because the capacity doubles, the copies happen at sizes 1, 2, 4, …, n, and their total is
1 + 2 + 4 + … + n < 2n. Spread over n pushes, that is fewer than 2 copies per push,
so a sequence of n pushes costs O(n) in total, which is O(1) per push.

**pop_back: O(1) amortized, O(n) worst case.**
Usually it just decrements `size`: O(1). When the vector becomes a quarter full it shrinks
to half and `realloc` may copy the remaining `n` elements: O(n). After a shrink the vector is
half full, so at least n more operations must happen before the next resize, and the
O(n) cost is again spread over n operations.

**Why shrink at 1/4 and not at 1/2.** With a 1/2 threshold, a full vector at the boundary
would *thrash*: push at size = capacity doubles it (copy n elements), the next pop brings
size back to exactly half and halves it again (copy n elements), and so on. Alternating
push/pop would then cost O(n) every time. With 1/4, after doubling (half full) or halving
(half full) the vector has to lose half of its elements or double its size before the next
resize, so every resize is paid for by Θ(n) cheap operations. The test
`PushPopAtBoundaryDoesNotThrash` checks this.

## Task 2 — files

```c
Vector *create_vector_from_file(const char *filename); /* NULL on any error */
int dump_vector_to_file(const Vector *vector, const char *filename); /* 0 ok, -1 error */
```

Text format (what `dump_vector_to_file` writes):

```
VECTOR
capacity <N>
size <M>
<e0> <e1> ... <eM-1>
```

Example: `VECTOR\ncapacity 10\nsize 3\n10 -20 30\n`. An empty vector has an empty last line.

- The loader restores the **exact saved capacity**. It uses an internal helper that
  allocates exactly `N` elements, not `create_vector`'s 2·N.
- Tokens may be separated by any whitespace (extra spaces, tabs, blank lines, `\r\n`).
- Validation is strict. The loader returns `NULL` (memory freed, file closed) for:
  a missing file or `NULL` filename, a wrong header (`VECTOR`, case-sensitive), a missing or reordered
  `capacity`/`size` field, `capacity < 1`, `size < 0`, `size > capacity`, too few elements,
  non-numeric or partly numeric values (`abc`, `2x`, `1.5`), values outside `int`,
  and trailing data after the last element.
- `dump_vector_to_file` returns `-1` for `NULL` arguments, an inconsistent vector, a path that
  cannot be opened, and write or `fclose` failures (tested with `/dev/full`).

## Additional task

| Method | Semantics |
|---|---|
| `copy` | Deep copy: new buffer, same size **and** capacity. |
| `find_index` | Index of the first occurrence, or `-1`. |
| `insert(v, pos, item)` | Valid `pos` is `0 … size`. `pos == size` appends. Grows like `push_back`. An invalid `pos` is ignored. |
| `remove_item(v, pos)` | Valid `pos` is `0 … size-1`. Shrinks like `pop_back`. An invalid `pos` is ignored. |
| `sort` | Ascending, `qsort` with the comparator `(a > b) - (a < b)`. It cannot overflow, unlike `a - b` with `INT_MIN`. |
| `subvector(v, start, end)` | Half-open range `[start, end)`, built like `create_vector(end - start)`. `start == end` → empty vector. `NULL` if `start > end` or `end > size`. |

## Tests

`tests/tests.cpp` has 65 gtest tests. The fixture always destroys the vector, even after a failed
`ASSERT`. They cover every function, including:
capacity doubling, the 20 → 10 shrink, no shrink above a quarter, pop on empty, capacity never below 1,
no thrashing at the boundary, clear keeping capacity and push/insert after clear,
`print` output (via `CaptureStdout`), deep-copy independence, insert/remove at the beginning, middle and end plus invalid
positions, sort with negatives, duplicates and `INT_MIN`/`INT_MAX`, valid/empty/invalid subvector, a file round trip
(elements and capacity, including `INT_MAX` and negatives), the exact file format, 23 invalid files, and dump errors.
Temporary files go to gtest's temp directory and are removed in `TearDown`.

`tests.cpp` has its own `main()`, which prints `All tests passed successfully.` like the assignment's
sample output. That is why `gtest_main` is not linked.

## Valgrind output

Actual output of `make valgrind` (WSL Ubuntu, valgrind 3.26.0).

Demo, `valgrind ./c_vector`:

```
==636== Memcheck, a memory error detector
==636== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==636== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==636== Command: ./c_vector
==636== 
Vector elements after push_back: 10 20 30 40 50
Size: 5
Capacity: 10
Vector elements after pop_back: 10 20 30 40
Vector elements after clear: 

Additional methods on: 42 -7 15 0 15 8
find_index(15): 2, find_index(99): -1
insert(0, 100): 100 42 -7 15 0 15 8
remove_item(3): 100 42 -7 0 15 8
sorted copy: -7 0 8 15 42 100
original:    100 42 -7 0 15 8
subvector(1, 4) of sorted copy: 0 8 15

Saving to demo_vector.txt: size 6, capacity 10
Loaded from file: 100 42 -7 0 15 8
Loaded size 6, capacity 10
==636== 
==636== HEAP SUMMARY:
==636==     in use at exit: 0 bytes in 0 blocks
==636==   total heap usage: 14 allocs, 14 frees, 13,896 bytes allocated
==636== 
==636== All heap blocks were freed -- no leaks are possible
==636== 
==636== For lists of detected and suppressed errors, rerun with: -s
==636== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

Tests, `valgrind ./test_c_vector`. The 130 per-test `[ RUN ]` / `[ OK ]` lines are cut out where marked:

```
==637== Memcheck, a memory error detector
==637== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==637== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==637== Command: ./test_c_vector
==637== 
[==========] Running 65 tests from 6 test suites.
[----------] Global test environment set-up.
... (65 tests: [ RUN ] / [ OK ] lines) ...
[----------] Global test environment tear-down
[==========] 65 tests from 6 test suites ran. (331 ms total)
[  PASSED  ] 65 tests.
All tests passed successfully.
==637== 
==637== HEAP SUMMARY:
==637==     in use at exit: 0 bytes in 0 blocks
==637==   total heap usage: 1,332 allocs, 1,332 frees, 621,409 bytes allocated
==637== 
==637== All heap blocks were freed -- no leaks are possible
==637== 
==637== For lists of detected and suppressed errors, rerun with: -s
==637== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```
