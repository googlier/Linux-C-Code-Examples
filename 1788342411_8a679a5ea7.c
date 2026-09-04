#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    arr->array = (int *)malloc(size * sizeof(int));
}

void populateArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void selectionSort(Array *arr) {
    for (int i = 0; i < arr->size-1; i++) {
        int min_index = i;
        for (int j = i+1; j < arr->size; j++) {
            if (arr->array[j] < arr->array[min_index]) {
                min_index = j;
            }
        }
        swap(&arr->array[min_index], &arr->array[i]);
    }
}

int main() {
    srand(time(0));
    Array arr;
    int size = rand() % MAX_SIZE + 1;
    initializeArray(&arr, size);
    populateArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    free(arr.array);
    return 0;
}