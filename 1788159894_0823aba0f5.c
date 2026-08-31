#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* bubbleSort(const Array *arr) {
    Array *sortedArr = (Array*)malloc(sizeof(Array));
    initArray(sortedArr);
    for (int i = 0; i < sortedArr->size - 1; i++) {
        for (int j = 0; j < sortedArr->size - i - 1; j++) {
            if (sortedArr->data[j] > sortedArr->data[j + 1]) {
                int temp = sortedArr->data[j];
                sortedArr->data[j] = sortedArr->data[j + 1];
                sortedArr->data[j + 1] = temp;
            }
        }
    }
    return sortedArr;
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr);
    printf("Original array: ");
    printArray(&arr);

    Array *sortedArr = bubbleSort(&arr);
    printf("Sorted array: ");
    printArray(sortedArr);

    free(sortedArr);
    return 0;
}