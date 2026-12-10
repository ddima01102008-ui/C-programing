#ifndef SEARCH_H
#define SEARCH_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NOT_FOUND (-1)

void fill_random(int *array, size_t size, int min, int max);

void print_array(const int *array, size_t size);

void bubble_sort(int *array, size_t size);

int binary_search_loop(const int *array, size_t size, int value);

#ifdef __cplusplus
}
#endif

#endif
