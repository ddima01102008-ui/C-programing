#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Vector {
    int *data;
    int size;
    int capacity;

    void (*push_back)(struct Vector *vector, int value);
    void (*pop_back)(struct Vector *vector);
    int (*get_size)(const struct Vector *vector);
    int (*get_capacity)(const struct Vector *vector);
    void (*clear)(struct Vector *vector);
    void (*print)(const struct Vector *vector);
    void (*destroy)(struct Vector *vector);

    struct Vector *(*copy)(const struct Vector *v);
    int (*find_index)(const struct Vector *v, int item);
    void (*insert)(struct Vector *v, size_t pos, int item);
    void (*remove_item)(struct Vector *v, size_t pos);
    void (*sort)(struct Vector *v);
    struct Vector *(*subvector)(struct Vector *v, size_t start, size_t end);
} Vector;

Vector *create_vector(int n);

Vector *create_vector_from_file(const char *filename);

int dump_vector_to_file(const Vector *vector, const char *filename);

#ifdef __cplusplus
}
#endif

#endif
