#include "search.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void fill_random(int *array, size_t size, int min, int max)
{
    for (size_t i = 0; i < size; i++) {
        array[i] = min + rand() % (max - min + 1);
    }
}

void print_array(const int *array, size_t size)
{
    for (size_t i = 0; i < size; i++) {
        printf(i == 0 ? "%d" : " %d", array[i]);
    }
    printf("\n");
}

/* Time: O(n^2) worst/average, O(n) best (sorted input, one pass).
   Extra space: O(1). */
void bubble_sort(int *array, size_t size)
{
    if (size < 2) {
        return;
    }
    /* After pass k the k largest elements are in their final places,
       so each pass can stop one element earlier. */
    for (size_t end = size - 1; end > 0; end--) {
        bool swapped = false;
        for (size_t i = 0; i < end; i++) {
            if (array[i] > array[i + 1]) {
                int tmp = array[i];
                array[i] = array[i + 1];
                array[i + 1] = tmp;
                swapped = true;
            }
        }
        if (!swapped) {
            break; /* no swaps: the array is already sorted */
        }
    }
}

/* Time: O(log n), the range halves on every step. Extra space: O(1). */
int binary_search_loop(const int *array, size_t size, int value)
{
    /* Search the half-open range [low, high). */
    size_t low = 0;
    size_t high = size;

    while (low < high) {
        size_t mid = low + (high - low) / 2; /* no overflow, unlike (low + high) / 2 */
        if (array[mid] == value) {
            return (int)mid;
        }
        if (array[mid] < value) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return NOT_FOUND;
}
