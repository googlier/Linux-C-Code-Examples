#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
} Iterator;

void initArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void destroyArray(Array *arr) {
    free(arr->data);
}

Iterator *createIterator(Array *array) {
    Iterator *it = (Iterator *)malloc(sizeof(Iterator));
    it->array = array;
    return it;
}

void destroyIterator(Iterator *it) {
    free(it);
}

int hasNext(Iterator *it) {
    return it->array->data != NULL && it->array->size > 0;
}

int next(Iterator *it) {
    int value = it->array->data[0];
    for (int i = 0; i < it->array->size - 1; i++) {
        it->array->data[i] = it->array->data[i + 1];
    }
    it->array->size--;
    return value;
}

int main() {
    srand(time(NULL));
    Array array;
    initArray(&array, ARRAY_SIZE);

    Iterator *it = createIterator(&array);
    while (hasNext(it)) {
        printf("%d ", next(it));
    }
    printf("\n");

    destroyIterator(it);
    destroyArray(&array);

    return 0;
}