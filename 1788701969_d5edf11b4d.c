#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void fillArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
}

void printArray(Array *arr) {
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
        int temp = arr->data[minIndex];
        arr->data[minIndex] = arr->data[i];
        arr->data[i] = temp;
    }
}

int main() {
    srand(time(0));
    Array arr;
    arr.size = 10;
    fillArray(&arr);
    printf("Original array: ");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);
    return 0;
}