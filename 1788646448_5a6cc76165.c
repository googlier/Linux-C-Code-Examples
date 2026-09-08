#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

Iterator *createIterator(Array *array) {
    Iterator *iterator = (Iterator *)malloc(sizeof(Iterator));
    iterator->array = array;
    iterator->index = 0;
    return iterator;
}

int hasNext(Iterator *iterator) {
    return iterator->index < iterator->array->size;
}

int next(Iterator *iterator) {
    return iterator->array->array[iterator->index++];
}

void freeIterator(Iterator *iterator) {
    free(iterator);
}

void shuffle(int *array, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

Array *createArray(int *array, int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->array = array;
    arr->size = size;
    shuffle(arr->array, size);
    return arr;
}

void freeArray(Array *array) {
    free(array->array);
    free(array);
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    Array *array = createArray(arr, size);
    Iterator *iterator = createIterator(array);

    while (hasNext(iterator)) {
        printf("%d ", next(iterator));
    }

    freeIterator(iterator);
    freeArray(array);

    return 0;
}