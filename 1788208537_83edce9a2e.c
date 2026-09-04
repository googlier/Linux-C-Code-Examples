#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *arr) {
    arr->data = (int *)malloc(arr->size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void insertSort(Array *arr) {
    for (int i = 1; i < arr->size; i++) {
        int key = arr->data[i];
        int j = i - 1;
        while (j >= 0 && arr->data[j] > key) {
            arr->data[j + 1] = arr->data[j];
            j--;
        }
        arr->data[j + 1] = key;
    }
}

int main() {
    Array arr = {NULL, SIZE};
    initArray(&arr);
    printf("Original array:\n");
    printArray(&arr);
    insertSort(&arr);
    printf("Sorted array:\n");
    printArray(&arr);
    free(arr.data);
    return 0;
}