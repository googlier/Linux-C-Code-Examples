#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

void initializeArray(Array *arr) {
    arr->size = 0;
}

void appendToArray(Array *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
}

Iterator* createIterator(Array *arr) {
    Iterator *iter = (Iterator*)malloc(sizeof(Iterator));
    iter->array = arr;
    iter->index = 0;
    return iter;
}

int hasNext(Iterator *iter) {
    return iter->index < iter->array->size;
}

int next(Iterator *iter) {
    return iter->array->data[iter->index++];
}

void freeIterator(Iterator *iter) {
    free(iter);
}

int findMax(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));
    Array arr;
    initializeArray(&arr);

    for (int i = 0; i < 10; i++) {
        appendToArray(&arr, rand() % 100);
    }

    Iterator *iter = createIterator(&arr);
    while (hasNext(iter)) {
        printf("%d ", next(iter));
    }
    printf("\n");

    int max = findMax(&arr);
    printf("Max value: %d\n", max);

    freeIterator(iter);
    return 0;
}