#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
} Array;

void fillArray(Array *array, int size) {
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(Array *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array array;
    int size = ARRAY_SIZE;

    fillArray(&array, size);
    printf("Original Array:\n");
    printArray(&array, size);

    bubbleSort(&array, size);
    printf("Sorted Array:\n");
    printArray(&array, size);

    return 0;
}