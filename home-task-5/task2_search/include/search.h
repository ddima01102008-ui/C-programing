#ifndef SEARCH_H
#define SEARCH_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Returned by binary_search_loop() when the value is not in the array. */
#define NOT_FOUND (-1)

/* Fills array[0..size-1] with random numbers in [min, max] (min <= max).
   The caller seeds rand() with srand(). */
void fill_random(int *array, size_t size, int min, int max);

/* Prints the elements separated by single spaces, then '\n'. */
void print_array(const int *array, size_t size);

/* Sorts the array in ascending order with bubble sort. Stops early when a
   pass makes no swaps, so an already sorted array takes one pass. */
void bubble_sort(int *array, size_t size);

/* Iterative binary search in an array sorted in ascending order.
   Returns the index of an element equal to value, or NOT_FOUND.
   With duplicates, the index of any one of the equal elements. */
int binary_search_loop(const int *array, size_t size, int value);

#ifdef __cplusplus
}
#endif

#endif /* SEARCH_H */
