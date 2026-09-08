#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void initializeArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int findMax(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < SIZE; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Array arr;
    initializeArray(&arr);
    printf("Array: ");
    printArray(&arr);
    printf("Max value: %d\n", findMax(&arr));
    return 0;
}