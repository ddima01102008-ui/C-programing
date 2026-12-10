/*
 * Time complexity (n = number of elements, here ARRAY_SIZE = 10):
 *   bubble_sort()        O(n^2) worst and average case: up to n-1 passes,
 *                        each comparing up to n-1 pairs.
 *                        O(n) best case: on sorted input the first pass
 *                        makes no swaps and the early-exit flag stops it.
 *   binary_search_loop() O(log n): every step halves the search range.
 *   Finding a value      O(n^2) + O(log n) = O(n^2): the sort dominates.
 *
 * Extra space: O(1). Both functions work in place with a few variables.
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

#define TOKEN_LEN 31
#define TOKEN_FORMAT "%31s"

static void discard_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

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

static bool read_int(const char *prompt, int *out)
{
    char token[TOKEN_LEN + 1];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (scanf(TOKEN_FORMAT, token) != 1) {
            return false;
        }
        bool ok = parse_int(token, out);
        discard_line();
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
