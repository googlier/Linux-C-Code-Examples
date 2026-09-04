#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

typedef struct {
    int* data;
    int size;
} Array;

Array* createArray(int size) {
    Array* array = (Array*)malloc(sizeof(Array));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fillArray(Array* array) {
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % MAX;
    }
}

void printArray(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array* array) {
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

int main() {
    srand(time(NULL));
    Array* array = createArray(MAX);
    fillArray(array);
    printf("Original Array: ");
    printArray(array);
    bubbleSort(array);
    printf("Sorted Array: ");
    printArray(array);
    free(array->data);
    free(array);
    return 0;
}