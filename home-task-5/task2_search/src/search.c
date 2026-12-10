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

void bubble_sort(int *array, size_t size)
{
    if (size < 2) {
        return;
    }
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
            break;
        }
    }
}

int binary_search_loop(const int *array, size_t size, int value)
{
    size_t low = 0;
    size_t high = size;

    while (low < high) {
        size_t mid = low + (high - low) / 2;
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
