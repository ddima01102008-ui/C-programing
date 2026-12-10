# Home Task 4

## Task 1 — rotate a matrix 90° clockwise in place (`task1_rotate.c`)

Fills a 4×4 matrix with random numbers 0–99, prints it, rotates it 90° clockwise
in place (transpose, then reverse every row) and prints the result.

```sh
gcc -std=c11 -Wall -Wextra -o task1_rotate task1_rotate.c
./task1_rotate
```

Self-test on a known matrix (`0 1 2 3 / 10 11 12 13 / ...`):

```sh
gcc -std=c11 -Wall -Wextra -DTEST -o task1_test task1_rotate.c
./task1_test
```

Complexity: time O(N²), space O(1) — no second array, only a temporary variable for swaps.

## Task 2 — break a Caesar cipher (`task2_caesar_break.c`)

Reads an encrypted English line, finds the key by frequency analysis
(chi-squared against standard English letter frequencies, all 26 keys tried)
and prints the key and the decrypted text. Encryption is a forward shift by
the key, as in Home Task 3; case and non-letters are kept.

```sh
gcc -std=c11 -Wall -Wextra -o task2_caesar_break task2_caesar_break.c
./task2_caesar_break
```

Example input: `Wkh txlfn eurzq ira mxpsv ryhu wkh odcb grj` → key 3.

Complexity: time O(n) for a text of length n (26 × 26 key checks are a constant),
extra space O(1) — only fixed arrays of 26 elements.
