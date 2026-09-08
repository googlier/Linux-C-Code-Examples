#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

Array* createArray(int size) {
    Array *array = (Array *)malloc(sizeof(Array));
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fillArray(Array *array) {
    for(int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(Array *array) {
    for(int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void sortArray(Array *array) {
    for(int i = 0; i < array->size - 1; i++) {
        for(int j = 0; j < array->size - i - 1; j++) {
            if(array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

void freeArray(Array *array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(0));
    int size = 10;
    Array *array = createArray(size);
    fillArray(array);
    printf("Original array: ");
    printArray(array);
    sortArray(array);
    printf("Sorted array: ");
    printArray(array);
    freeArray(array);
    return 0;
}