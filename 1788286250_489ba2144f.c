#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addToArray(Array *arr, int value) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void shuffleArray(Array *arr) {
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array myArray;
    initArray(&myArray);

    for (int i = 0; i < 15; i++) {
        addToArray(&myArray, i);
    }

    shuffleArray(&myArray);

    printArray(&myArray);

    return 0;
}