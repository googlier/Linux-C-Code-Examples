#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} DynamicArray;

void initArray(DynamicArray *array, size_t initialCapacity) {
    array->data = (int *)malloc(initialCapacity * sizeof(int));
    array->size = 0;
    array->capacity = initialCapacity;
}

void freeArray(DynamicArray *array) {
    free(array->data);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
}

void pushBack(DynamicArray *array, int value) {
    if (array->size >= array->capacity) {
        array->capacity = array->capacity ? array->capacity * 2 : 1;
        array->data = (int *)realloc(array->data, array->capacity * sizeof(int));
    }
    array->data[array->size++] = value;
}

int popBack(DynamicArray *array) {
    if (array->size == 0) {
        return -1;
    }
    return array->data[--array->size];
}

int main() {
    srand(time(NULL));
    DynamicArray array;
    initArray(&array, 10);

    for (int i = 0; i < 20; ++i) {
        pushBack(&array, rand() % 100);
    }

    printf("Initial array: ");
    for (size_t i = 0; i < array.size; ++i) {
        printf("%d ", array.data[i]);
    }
    printf("\n");

    while (array.size > 0) {
        int value = popBack(&array);
        printf("Popped value: %d\n", value);
    }

    freeArray(&array);
    return 0;
}