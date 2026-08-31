```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

typedef struct {
    Array array;
} ArrayContainer;

typedef struct {
    ArrayContainer* container;
    int index;
} ArrayIterator;

void initArray(Array* arr, int* values, int count) {
    arr->size = count;
    for (int i = 0; i < count; i++) {
        arr->data[i] = values[i];
    }
}

ArrayContainer* createArrayContainer(int* values, int count) {
    ArrayContainer* container = (ArrayContainer*)malloc(sizeof(ArrayContainer));
    initArray(&container->array, values, count);
    return container;
}

void freeArrayContainer(ArrayContainer* container) {
    free(container);
}

ArrayIterator* createArrayIterator(ArrayContainer* container) {
    ArrayIterator* iterator = (ArrayIterator*)malloc(sizeof(ArrayIterator));
    iterator->container = container;
    iterator->index = 0;
    return iterator;
}

void freeArrayIterator(ArrayIterator* iterator) {
    free(iterator);
}

int hasNext(ArrayIterator* iterator) {
    return iterator->index < iterator->container->array.size;
}

int next(ArrayIterator* iterator) {
    return iterator->container->array.data[iterator->index++];
}

int main() {
    srand(time(NULL));
    int values[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        values[i] = rand() % 100;
    }

    ArrayContainer* container = createArrayContainer(values, ARRAY_SIZE);
    ArrayIterator* iterator = createArrayIterator(container);

    while (hasNext(iterator)) {
        printf("%d ", next(iterator));
    }

    freeArrayIterator(iterator);
    freeArrayContainer(container);

    return 0;
}
```