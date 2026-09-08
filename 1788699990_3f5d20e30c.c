#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void printArray(const Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    int i, j, temp;
    for (i = 0; i < SIZE-1; i++) {
        for (j = 0; j < SIZE-i-1; j++) {
            if (arr->data[j] > arr->data[j+1]) {
                temp = arr->data[j];
                arr->data[j] = arr->data[j+1];
                arr->data[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array arr;
    initializeArray(&arr);
    printf("Original array: ");
    printArray(&arr);
    bubbleSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    return 0;
}