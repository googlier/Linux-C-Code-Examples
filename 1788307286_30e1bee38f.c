#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
}

void fillArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array *array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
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
    Array myArray;
    initializeArray(&myArray, ARRAY_SIZE);
    fillArray(&myArray);
    printf("Unsorted array:\n");
    printArray(&myArray);
    bubbleSort(&myArray);
    printf("Sorted array:\n");
    printArray(&myArray);
    free(myArray.data);
    return 0;
}