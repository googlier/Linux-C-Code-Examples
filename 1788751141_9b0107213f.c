#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

void initArray(Array *arr) {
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

Array *bubbleSort(Array *arr) {
    int temp;
    int swapped;
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        swapped = 0;
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
    return arr;
}

int main() {
    srand(time(0));
    Array myArray;
    initArray(&myArray);
    printf("Original Array: ");
    printArray(&myArray);
    bubbleSort(&myArray);
    printf("Sorted Array: ");
    printArray(&myArray);
    return 0;
}