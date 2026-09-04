#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    size_t size;
} Array;

void initArray(Array *array, size_t size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    srand(time(0));
    for (size_t i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(const Array *array) {
    for (size_t i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array *array) {
    for (size_t i = 0; i < array->size; i++) {
        for (size_t j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array array;
    initArray(&array, 10);
    printf("Original array: ");
    printArray(&array);
    bubbleSort(&array);
    printf("Sorted array: ");
    printArray(&array);
    free(array.data);
    return 0;
}