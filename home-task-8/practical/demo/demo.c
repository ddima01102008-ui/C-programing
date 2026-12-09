#include <stdio.h>

#include "vector.h"

#define DEMO_FILE "demo_vector.txt"

int main(void)
{
    /* ---- Task 1: the scenario from the assignment ---- */
    Vector *vector = create_vector(5);
    if (!vector) {
        fprintf(stderr, "Failed to create vector.\n");
        return 1;
    }

    vector->push_back(vector, 10);
    vector->push_back(vector, 20);
    vector->push_back(vector, 30);
    vector->push_back(vector, 40);
    vector->push_back(vector, 50);

    printf("Vector elements after push_back: ");
    vector->print(vector);
    printf("Size: %d\n", vector->get_size(vector));
    printf("Capacity: %d\n", vector->get_capacity(vector));

    vector->pop_back(vector);
    printf("Vector elements after pop_back: ");
    vector->print(vector);

    vector->clear(vector);
    printf("Vector elements after clear: ");
    vector->print(vector);

    /* ---- Additional task ---- */
    int values[] = {42, -7, 15, 0, 15, 8};
    for (size_t i = 0; i < sizeof values / sizeof values[0]; i++) {
        vector->push_back(vector, values[i]);
    }
    printf("\nAdditional methods on: ");
    vector->print(vector);

    printf("find_index(15): %d, find_index(99): %d\n",
           vector->find_index(vector, 15), vector->find_index(vector, 99));

    vector->insert(vector, 0, 100);
    printf("insert(0, 100): ");
    vector->print(vector);

    vector->remove_item(vector, 3);
    printf("remove_item(3): ");
    vector->print(vector);

    Vector *copy = vector->copy(vector);
    if (copy) {
        copy->sort(copy);
        printf("sorted copy: ");
        copy->print(copy);
        printf("original:    ");
        vector->print(vector);

        Vector *sub = copy->subvector(copy, 1, 4);
        if (sub) {
            printf("subvector(1, 4) of sorted copy: ");
            sub->print(sub);
            sub->destroy(sub);
        }
        copy->destroy(copy);
    }

    /* ---- Task 2: file round trip ---- */
    printf("\nSaving to " DEMO_FILE ": size %d, capacity %d\n",
           vector->get_size(vector), vector->get_capacity(vector));
    if (dump_vector_to_file(vector, DEMO_FILE) != 0) {
        fprintf(stderr, "Failed to save vector.\n");
    } else {
        Vector *loaded = create_vector_from_file(DEMO_FILE);
        if (loaded) {
            printf("Loaded from file: ");
            loaded->print(loaded);
            printf("Loaded size %d, capacity %d\n",
                   loaded->get_size(loaded), loaded->get_capacity(loaded));
            loaded->destroy(loaded);
        } else {
            fprintf(stderr, "Failed to load vector.\n");
        }
        remove(DEMO_FILE);
    }

    vector->destroy(vector);
    return 0;
}
