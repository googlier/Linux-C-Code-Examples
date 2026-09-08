#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *array) {
    array->size = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void insertionSort(Array *array) {
    for (int i = 1; i < array->size; i++) {
        int key = array->data[i];
        int j = i - 1;
        while (j >= 0 && array->data[j] > key) {
            array->data[j + 1] = array->data[j];
            j--;
        }
        array->data[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    Array array;
    initArray(&array);
    printf("Original array:\n");
    printArray(&array);
    insertionSort(&array);
    printf("Sorted array:\n");
    printArray(&array);
    return 0;
}