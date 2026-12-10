#include "vector.h"

#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- memory helpers ---------- */

/* Resizes the element buffer to exactly new_cap elements (at least 1).
   realloc(NULL, n) works like malloc, so this also re-allocates after clear().
   On failure the old buffer and capacity stay untouched: no data is lost. */
static int set_capacity(Vector *v, int new_cap)
{
    if (new_cap < 1) {
        new_cap = 1;
    }
    if ((size_t)new_cap > SIZE_MAX / sizeof(int)) {
        return -1;
    }
    int *p = realloc(v->data, (size_t)new_cap * sizeof(int));
    if (p == NULL) {
        return -1;
    }
    v->data = p;
    v->capacity = new_cap;
    return 0;
}

/* Makes room for one more element: re-allocates the buffer after clear()
   and doubles the capacity when size == capacity. Returns 0 or -1. */
static int ensure_room(Vector *v)
{
    if (v->data == NULL && set_capacity(v, v->capacity) != 0) {
        return -1;
    }
    if (v->size < v->capacity) {
        return 0;
    }
    if (v->capacity == INT_MAX) {
        return -1; /* size cannot grow past INT_MAX */
    }
    int new_cap = v->capacity > INT_MAX / 2 ? INT_MAX : v->capacity * 2;
    return set_capacity(v, new_cap);
}

/* Halves the capacity when only a quarter (or less) of it is used.
   The assignment's example (capacity 20, size 5 -> 10) needs "<=".
   A failed shrink keeps the bigger buffer, which is still valid. */
static void shrink_if_sparse(Vector *v)
{
    if (v->capacity > 1 && v->size <= v->capacity / 4) {
        (void)set_capacity(v, v->capacity / 2);
    }
}

/* ---------- Task 1 methods ---------- */

/*
 * Time complexity (n = number of elements):
 *
 * push_back: O(1) amortized, O(n) worst case.
 *   If there is free capacity, one element is written: O(1).
 *   If the vector is full, a buffer twice as large is allocated and all n
 *   elements are copied: O(n). Because the capacity doubles, copies happen at
 *   sizes 1, 2, 4, ..., n, and 1 + 2 + 4 + ... + n < 2n. Spread over n pushes
 *   that is fewer than 2 copies per push, so O(1) per push on average.
 *
 * pop_back: O(1) amortized, O(n) worst case.
 *   Usually it only decrements size: O(1). When the vector becomes a quarter
 *   full it shrinks to half and realloc may copy the remaining n elements:
 *   O(n). After a shrink the vector is half full, so at least n more
 *   operations are needed before the next resize.
 *
 * Shrinking at 1/4 and not at 1/2 avoids thrashing: with 1/2, alternating
 * push and pop at the boundary would resize (O(n)) on every call.
 */

static void vec_push_back(Vector *v, int value)
{
    if (v == NULL || ensure_room(v) != 0) {
        return;
    }
    v->data[v->size++] = value;
}

static void vec_pop_back(Vector *v)
{
    if (v == NULL || v->size == 0) {
        return;
    }
    v->size--;
    shrink_if_sparse(v);
}

static int vec_get_size(const Vector *v)
{
    return v != NULL ? v->size : 0;
}

static int vec_get_capacity(const Vector *v)
{
    return v != NULL ? v->capacity : 0;
}

static void vec_clear(Vector *v)
{
    if (v == NULL) {
        return;
    }
    free(v->data);
    v->data = NULL; /* capacity is kept; memory comes back on the next push */
    v->size = 0;
}

static void vec_print(const Vector *v)
{
    if (v != NULL) {
        for (int i = 0; i < v->size; i++) {
            printf(i == 0 ? "%d" : " %d", v->data[i]);
        }
    }
    printf("\n");
}

static void vec_destroy(Vector *v)
{
    if (v == NULL) {
        return;
    }
    free(v->data);
    free(v);
}

/* ---------- additional methods ---------- */

static Vector *alloc_vector(int capacity);

static Vector *vec_copy(const Vector *v)
{
    if (v == NULL) {
        return NULL;
    }
    Vector *c = alloc_vector(v->capacity);
    if (c == NULL) {
        return NULL;
    }
    if (v->size > 0) {
        memcpy(c->data, v->data, (size_t)v->size * sizeof(int));
    }
    c->size = v->size;
    return c;
}

static int vec_find_index(const Vector *v, int item)
{
    if (v == NULL) {
        return -1;
    }
    for (int i = 0; i < v->size; i++) {
        if (v->data[i] == item) {
            return i;
        }
    }
    return -1;
}

static void vec_insert(Vector *v, size_t pos, int item)
{
    if (v == NULL || pos > (size_t)v->size || ensure_room(v) != 0) {
        return;
    }
    memmove(v->data + pos + 1, v->data + pos, ((size_t)v->size - pos) * sizeof(int));
    v->data[pos] = item;
    v->size++;
}

static void vec_remove_item(Vector *v, size_t pos)
{
    if (v == NULL || pos >= (size_t)v->size) {
        return;
    }
    memmove(v->data + pos, v->data + pos + 1, ((size_t)v->size - pos - 1) * sizeof(int));
    v->size--;
    shrink_if_sparse(v);
}

/* (a > b) - (a < b) never overflows, unlike a - b (INT_MIN - 1). */
static int compare_ints(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

static void vec_sort(Vector *v)
{
    if (v == NULL || v->size < 2) {
        return;
    }
    qsort(v->data, (size_t)v->size, sizeof(int), compare_ints);
}

/* The result is built like create_vector(end - start): capacity = 2 * count. */
static Vector *vec_subvector(Vector *v, size_t start, size_t end)
{
    if (v == NULL || start > end || end > (size_t)v->size) {
        return NULL;
    }
    size_t count = end - start;
    Vector *s = create_vector((int)count);
    if (s == NULL) {
        return NULL;
    }
    if (count > 0) {
        memcpy(s->data, v->data + start, count * sizeof(int));
    }
    s->size = (int)count;
    return s;
}

/* ---------- construction ---------- */

static void bind_methods(Vector *v)
{
    v->push_back = vec_push_back;
    v->pop_back = vec_pop_back;
    v->get_size = vec_get_size;
    v->get_capacity = vec_get_capacity;
    v->clear = vec_clear;
    v->print = vec_print;
    v->destroy = vec_destroy;
    v->copy = vec_copy;
    v->find_index = vec_find_index;
    v->insert = vec_insert;
    v->remove_item = vec_remove_item;
    v->sort = vec_sort;
    v->subvector = vec_subvector;
}

/* Empty vector with exactly `capacity` elements allocated (at least 1).
   create_vector() doubles the request; the file loader needs the exact value. */
static Vector *alloc_vector(int capacity)
{
    Vector *v = malloc(sizeof *v);
    if (v == NULL) {
        return NULL;
    }
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
    if (set_capacity(v, capacity) != 0) {
        free(v);
        return NULL;
    }
    bind_methods(v);
    return v;
}

Vector *create_vector(int n)
{
    if (n < 0 || n > INT_MAX / 2) {
        return NULL;
    }
    return alloc_vector(n == 0 ? 1 : n * 2);
}

/* ---------- Task 2: file I/O ---------- */

#define TOKEN_MAX 32 /* longest valid token is "-2147483648" (11 chars) */

/* Reads the next whitespace-separated token.
   Returns 1 for a token, 0 at end of file, -1 on read error or a token too long. */
static int next_token(FILE *f, char *buf)
{
    int c;
    do {
        c = fgetc(f);
    } while (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f');
    if (c == EOF) {
        return ferror(f) ? -1 : 0;
    }
    size_t len = 0;
    while (c != EOF && c != ' ' && c != '\t' && c != '\n' && c != '\r' && c != '\v' && c != '\f') {
        if (len + 1 >= TOKEN_MAX) {
            return -1;
        }
        buf[len++] = (char)c;
        c = fgetc(f);
    }
    buf[len] = '\0';
    return ferror(f) ? -1 : 1;
}

/* Parses a whole token as an int in [min, max]. Returns 0 or -1. */
static int parse_int(const char *s, long min, long max, int *out)
{
    char *end;
    errno = 0;
    long value = strtol(s, &end, 10);
    if (end == s || *end != '\0' || errno == ERANGE || value < min || value > max) {
        return -1;
    }
    *out = (int)value;
    return 0;
}

/* Reads "<key> <int>" and checks the int against [min, max]. */
static int read_field(FILE *f, const char *key, long min, long max, int *out)
{
    char tok[TOKEN_MAX];
    if (next_token(f, tok) != 1 || strcmp(tok, key) != 0) {
        return -1;
    }
    if (next_token(f, tok) != 1) {
        return -1;
    }
    return parse_int(tok, min, max, out);
}

Vector *create_vector_from_file(const char *filename)
{
    if (filename == NULL) {
        return NULL;
    }
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return NULL;
    }

    Vector *v = NULL;
    char tok[TOKEN_MAX];
    int capacity;
    int size;

    if (next_token(f, tok) != 1 || strcmp(tok, "VECTOR") != 0) {
        goto fail;
    }
    if (read_field(f, "capacity", 1, INT_MAX, &capacity) != 0 ||
        read_field(f, "size", 0, INT_MAX, &size) != 0 || size > capacity) {
        goto fail;
    }
    v = alloc_vector(capacity);
    if (v == NULL) {
        goto fail;
    }
    for (int i = 0; i < size; i++) {
        if (next_token(f, tok) != 1 || parse_int(tok, INT_MIN, INT_MAX, &v->data[i]) != 0) {
            goto fail;
        }
    }
    if (next_token(f, tok) != 0) { /* trailing garbage or a read error */
        goto fail;
    }
    v->size = size;
    fclose(f);
    return v;

fail:
    vec_destroy(v);
    fclose(f);
    return NULL;
}

int dump_vector_to_file(const Vector *vector, const char *filename)
{
    if (vector == NULL || filename == NULL || vector->size < 0 ||
        vector->size > vector->capacity || (vector->size > 0 && vector->data == NULL)) {
        return -1;
    }
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return -1;
    }
    int ok = fprintf(f, "VECTOR\ncapacity %d\nsize %d\n", vector->capacity, vector->size) >= 0;
    for (int i = 0; ok && i < vector->size; i++) {
        ok = fprintf(f, i == 0 ? "%d" : " %d", vector->data[i]) >= 0;
    }
    ok = ok && fputc('\n', f) != EOF && !ferror(f);
    if (fclose(f) != 0) { /* buffered data is written here: /dev/full fails here */
        ok = 0;
    }
    return ok ? 0 : -1;
}
