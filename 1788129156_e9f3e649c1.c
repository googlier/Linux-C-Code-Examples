```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int count;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->elements = (int*)malloc(initialSize * sizeof(int));
    array->count = 0;
    return array;
}

void addElement(DynamicArray *array, int element) {
    if (array->count == ARRAY_SIZE) {
        int *newElements = (int*)realloc(array->elements, ARRAY_SIZE * 2 * sizeof(int));
        array->elements = newElements;
        ARRAY_SIZE *= 2;
    }
    array->elements[array->count++] = element;
}

int getElement(DynamicArray *array, int index) {
    if (index < 0 || index >= array->count) {
        return -1;
    }
    return array->elements[index];
}

void freeDynamicArray(DynamicArray *array) {
    free(array->elements);
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(5);

    for (int i = 0; i < 15; i++) {
        addElement(array, rand() % 100);
    }

    for (int i = 0; i < array->count; i++) {
        printf("Element at index %d: %d\n", i, getElement(array, i));
    }

    freeDynamicArray(array);
    return 0;
}
```