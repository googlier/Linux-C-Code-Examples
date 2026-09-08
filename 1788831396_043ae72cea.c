#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 1000;
    }
}

void bubbleSort(Array *array) {
    int temp;
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    Array array;
    initializeArray(&array, ARRAY_SIZE);
    printf("Unsorted Array:\n");
    printArray(&array);
    bubbleSort(&array);
    printf("Sorted Array:\n");
    printArray(&array);
    free(array.data);
    return 0;
}