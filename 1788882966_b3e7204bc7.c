#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int length;
} DynamicArray;

void initialize(DynamicArray *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->length = size;
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->length; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void selectionSort(DynamicArray *array) {
    for (int i = 0; i < array->length - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < array->length; j++) {
            if (array->data[j] < array->data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = array->data[i];
            array->data[i] = array->data[minIndex];
            array->data[minIndex] = temp;
        }
    }
}

int main() {
    srand(time(NULL));
    DynamicArray array;
    initialize(&array, SIZE);
    printf("Original array: ");
    printArray(&array);
    selectionSort(&array);
    printf("Sorted array: ");
    printArray(&array);
    free(array.data);
    return 0;
}