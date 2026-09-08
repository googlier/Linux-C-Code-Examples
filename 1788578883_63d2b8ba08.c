#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array array;
} ArrayContainer;

void initializeArray(Array *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
}

void fillArray(Array *array, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = min + rand() % (max - min + 1);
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
    ArrayContainer container;
    initializeArray(&container.array, ARRAY_SIZE);
    fillArray(&container.array, 1, 100);
    printf("Original Array: ");
    printArray(&container.array);
    bubbleSort(&container.array);
    printf("Sorted Array: ");
    printArray(&container.array);
    free(container.array.data);
    return 0;
}