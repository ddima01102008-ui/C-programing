/*
 * Home task #5, Task 2: bubble sort + iterative binary search.
 *
 * Time complexity (n = number of elements, here ARRAY_SIZE = 10):
 *   bubble_sort()        O(n^2) worst and average case: up to n-1 passes,
 *                        each comparing up to n-1 pairs.
 *                        O(n) best case: on sorted input the first pass
 *                        makes no swaps and the early-exit flag stops it.
 *   binary_search_loop() O(log n): every step halves the search range.
 *   Finding a value      O(n^2) + O(log n) = O(n^2): the sort dominates.
 *
 * Extra space: O(1). Both functions work in place with a few variables.
 *
 * For a single search, sorting first is not worth it: a linear search scans
 * the unsorted array once in O(n), cheaper than O(n^2) sort + O(log n) search.
 * Sort + binary search pays off only when the same array is searched many
 * times (and with an O(n log n) sort instead of bubble sort).
 */
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "search.h"

#define ARRAY_SIZE 10
#define RANDOM_MIN 0
#define RANDOM_MAX 99

/* Longest token accepted as a number; INT_MIN has 11 characters. */
#define TOKEN_LEN 31
#define TOKEN_FORMAT "%31s" /* must match TOKEN_LEN */

/* Skips the rest of the current input line. */
static void discard_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Converts the whole token to an int. False for non-numbers ("abc"),
   partly numeric tokens ("12x", "1.5") and values outside int. */
static bool parse_int(const char *token, int *out)
{
    char *end;
    errno = 0;
    long value = strtol(token, &end, 10);
    if (end == token || *end != '\0' || errno == ERANGE
        || value < INT_MIN || value > INT_MAX) {
        return false;
    }
    *out = (int)value;
    return true;
}

/* Asks until the user enters a valid integer. False on end of input. */
static bool read_int(const char *prompt, int *out)
{
    char token[TOKEN_LEN + 1];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (scanf(TOKEN_FORMAT, token) != 1) {
            return false; /* EOF or read error */
        }
        bool ok = parse_int(token, out);
        discard_line(); /* drop anything typed after the first word */
        if (ok) {
            return true;
        }
        printf("Invalid input '%s': please enter an integer.\n", token);
    }
}

int main(void)
{
    int array[ARRAY_SIZE];
    int value;

    srand((unsigned)time(NULL));

    fill_random(array, ARRAY_SIZE, RANDOM_MIN, RANDOM_MAX);
    printf("Random array: ");
    print_array(array, ARRAY_SIZE);

    if (!read_int("Enter a value to search for: ", &value)) {
        fprintf(stderr, "\nNo input.\n");
        return 1;
    }

    bubble_sort(array, ARRAY_SIZE);
    printf("Sorted array: ");
    print_array(array, ARRAY_SIZE);

    int index = binary_search_loop(array, ARRAY_SIZE, value);
    if (index != NOT_FOUND) {
        printf("The array contains %d (index %d in the sorted array).\n", value, index);
    } else {
        printf("The array does not contain %d.\n", value);
    }
    return 0;
}
