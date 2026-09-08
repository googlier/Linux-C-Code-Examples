#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

typedef struct {
    int *elements;
    int size;
} Array;

void initializeArray(Array *array) {
    array->elements = (int *)malloc(array->size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 100;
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

int main() {
    Array array = {NULL, ARRAY_SIZE};
    initializeArray(&array);
    bubbleSort(array.elements, array.size);
    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.elements[i]);
    }
    free(array.elements);
    return 0;
}