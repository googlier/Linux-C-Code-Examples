#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

Array* createArray(int size) {
    Array *array = (Array*) malloc(sizeof(Array));
    array->data = (int*) malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void populateArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(Array *array) {
    for (int i = 0; i < array->size-1; i++) {
        for (int j = 0; j < array->size-i-1; j++) {
            if (array->data[j] > array->data[j+1]) {
                swap(&array->data[j], &array->data[j+1]);
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *array = createArray(SIZE);
    populateArray(array);
    printf("Original Array: ");
    printArray(array);
    bubbleSort(array);
    printf("Sorted Array: ");
    printArray(array);
    free(array->data);
    free(array);
    return 0;
}