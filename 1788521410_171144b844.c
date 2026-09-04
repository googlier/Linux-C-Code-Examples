#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

void initializeArray(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void reverseArray(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE / 2; i++) {
        int temp = arr->data[i];
        arr->data[i] = arr->data[ARRAY_SIZE - i - 1];
        arr->data[ARRAY_SIZE - i - 1] = temp;
    }
}

int main() {
    srand(time(0));
    Array arr;
    initializeArray(&arr);
    printArray(&arr);
    reverseArray(&arr);
    printArray(&arr);
    return 0;
}