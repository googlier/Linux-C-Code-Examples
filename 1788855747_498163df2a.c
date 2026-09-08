#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = rand() % MAX_NUM + 1;
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void selectionSort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->data[j] < arr->data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = arr->data[i];
            arr->data[i] = arr->data[minIndex];
            arr->data[minIndex] = temp;
        }
    }
}

int main() {
    srand(time(0));
    Array arr;
    initializeArray(&arr);
    printf("Original Array:\n");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted Array:\n");
    printArray(&arr);
    return 0;
}