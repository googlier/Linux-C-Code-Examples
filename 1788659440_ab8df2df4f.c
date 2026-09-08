#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element elements[ARRAY_SIZE];
    int count;
} Array;

Array* createArray() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->count = 0;
    return arr;
}

void insertElement(Array* arr, int value) {
    if (arr->count < ARRAY_SIZE) {
        arr->elements[arr->count].value = value;
        arr->count++;
    }
}

int getElement(Array* arr, int index) {
    if (index >= 0 && index < arr->count) {
        return arr->elements[index].value;
    }
    return -1;
}

void deleteArray(Array* arr) {
    free(arr);
}

int main() {
    srand(time(NULL));

    Array* arr = createArray();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertElement(arr, rand() % 100);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Element at index %d: %d\n", i, getElement(arr, i));
    }

    deleteArray(arr);

    return 0;
}