#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
}

void fillArrayWithRandom(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void displayArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void insertionSort(Array *arr) {
    for (int i = 1; i < arr->size; i++) {
        int key = arr->data[i];
        int j = i - 1;
        while (j >= 0 && arr->data[j] > key) {
            arr->data[j + 1] = arr->data[j];
            j = j - 1;
        }
        arr->data[j + 1] = key;
    }
}

int main() {
    Array arr;
    initializeArray(&arr);
    fillArrayWithRandom(&arr);
    printf("Original Array: ");
    displayArray(&arr);
    insertionSort(&arr);
    printf("Sorted Array: ");
    displayArray(&arr);
    free(arr.data);
    return 0;
}