#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *elements;
    int count;
} Array;

void initializeArray(Array *array, int size) {
    array->elements = (int *)malloc(size * sizeof(int));
    array->count = size;
}

void populateArray(Array *array) {
    srand(time(NULL));
    for (int i = 0; i < array->count; i++) {
        array->elements[i] = rand() % MAX;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

void insertionSort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j = j - 1;
        }
        array[j + 1] = key;
    }
}

int main() {
    Array array;
    initializeArray(&array, MAX);
    populateArray(&array);
    printf("Original Array: ");
    printArray(&array);
    insertionSort(array.elements, array.count);
    printf("Sorted Array: ");
    printArray(&array);
    free(array.elements);
    return 0;
}