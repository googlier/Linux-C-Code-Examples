#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createArray(int size) {
    DynamicArray *array = malloc(sizeof(DynamicArray));
    array->data = malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void deleteArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void fillArray(DynamicArray *array) {
    srand(time(0));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 1000;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubbleSort(DynamicArray *array) {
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
    DynamicArray *array = createArray(ARRAY_SIZE);
    fillArray(array);
    printf("Original Array: ");
    printArray(array);
    bubbleSort(array);
    printf("Sorted Array: ");
    printArray(array);
    deleteArray(array);
    return 0;
}