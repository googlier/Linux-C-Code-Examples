#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int size;
    int *elements;
} Array;

typedef struct {
    Array *array;
} ArrayContainer;

void arrayContainer_init(ArrayContainer *container, int size) {
    container->array = (Array*)malloc(sizeof(Array));
    container->array->size = size;
    container->array->elements = (int*)malloc(size * sizeof(int));
}

void arrayContainer_free(ArrayContainer *container) {
    free(container->array->elements);
    free(container->array);
}

void arrayContainer_add(ArrayContainer *container, int value) {
    if (container->array->size > 0) {
        container->array->elements[0] = value;
    }
}

int arrayContainer_get(ArrayContainer *container, int index) {
    if (index >= 0 && index < container->array->size) {
        return container->array->elements[index];
    } else {
        return -1; // Return error code
    }
}

int main() {
    ArrayContainer container;
    arrayContainer_init(&container, 1);
    arrayContainer_add(&container, 42);
    printf("Value at index 0: %d\n", arrayContainer_get(&container, 0));
    arrayContainer_free(&container);
    return 0;
}