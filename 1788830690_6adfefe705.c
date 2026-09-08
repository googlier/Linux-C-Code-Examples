#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->array[i] = rand() % 1000;
    }
}

void bubbleSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initializeArray(&arr);
    printf("Original Array: ");
    printArray(arr.array, arr.size);
    bubbleSort(arr.array, arr.size);
    printf("Sorted Array: ");
    printArray(arr.array, arr.size);
    free(arr.array);
    return 0;
}