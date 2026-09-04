#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void initializeArray(Array *arr) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void selectionSort(Array *arr) {
    for (int i = 0; i < SIZE - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < SIZE; j++) {
            if (arr->data[j] < arr->data[minIdx]) {
                minIdx = j;
            }
        }
        int temp = arr->data[minIdx];
        arr->data[minIdx] = arr->data[i];
        arr->data[i] = temp;
    }
}

int main() {
    Array arr;
    initializeArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    return 0;
}