#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Dynamic array of int, modelled after C++ std::vector.
 *
 * All operations are reached through the function pointers stored in the
 * struct: vector->push_back(vector, 10). The only free functions are
 * create_vector() and the two file functions of Task 2.
 *
 * Invariants:
 *   0 <= size <= capacity, capacity >= 1.
 *   data == NULL only after clear(); the next push_back()/insert()
 *   allocates `capacity` elements again.
 */
typedef struct Vector {
    int *data;     /* Pointer to the integer array */
    int size;      /* Current number of elements in the vector */
    int capacity;  /* Total allocated capacity for the vector */

    /* Adds an integer to the end; doubles the capacity when size == capacity. */
    void (*push_back)(struct Vector *vector, int value);
    /* Removes the last element (no-op when empty); halves the capacity
       when size <= capacity / 4 afterwards. */
    void (*pop_back)(struct Vector *vector);
    /* Returns the current size of the vector. */
    int (*get_size)(const struct Vector *vector);
    /* Returns the total capacity of the vector. */
    int (*get_capacity)(const struct Vector *vector);
    /* Frees the elements and sets size to 0; capacity is kept. */
    void (*clear)(struct Vector *vector);
    /* Prints the elements separated by single spaces, then '\n'. */
    void (*print)(const struct Vector *vector);
    /* Frees all memory associated with the vector (elements and struct). */
    void (*destroy)(struct Vector *vector);

    /* ---- Additional task ---- */

    /* Deep copy with the same size and capacity; NULL on failure. */
    struct Vector *(*copy)(const struct Vector *v);
    /* Index of the first occurrence of the item, or -1. */
    int (*find_index)(const struct Vector *v, int item);
    /* Inserts the item before position pos, 0 <= pos <= size (pos == size
       appends). Grows like push_back. Invalid pos: ignored. */
    void (*insert)(struct Vector *v, size_t pos, int item);
    /* Removes the item at pos, 0 <= pos < size. Shrinks like pop_back.
       Invalid pos: ignored. */
    void (*remove_item)(struct Vector *v, size_t pos);
    /* Sorts the elements in ascending order. */
    void (*sort)(struct Vector *v);
    /* New vector holding the half-open range [start, end) of v.
       start == end gives an empty vector; NULL if start > end or end > size. */
    struct Vector *(*subvector)(struct Vector *v, size_t start, size_t end);
} Vector;

/* Creates an empty vector for n elements: capacity = 2 * n (1 for n == 0).
   Returns NULL for negative n, too large n or allocation failure. */
Vector *create_vector(int n);

/* Creates a vector by reading elements from a text file.
   File format (written by dump_vector_to_file):
       VECTOR
       capacity <N>
       size <M>
       <e0> <e1> ... <eM-1>
   Restores the saved capacity exactly. Returns NULL on any error. */
Vector *create_vector_from_file(const char *filename);

/* Dumps vector contents to a text file. Returns 0 on success, -1 on error. */
int dump_vector_to_file(const Vector *vector, const char *filename);

#ifdef __cplusplus
}
#endif

#endif /* VECTOR_H */
