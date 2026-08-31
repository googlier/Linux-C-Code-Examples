```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *array, int size) {
    array->size = size;
    array->data = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 1000;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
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
    srand(time(0));
    Array array;
    initArray(&array, ARRAY_SIZE);
    printf("Original array:\n");
    printArray(&array);
    insertionSort(array.data, array.size);
    printf("Sorted array:\n");
    printArray(&array);
    free(array.data);
    return 0;
}
```