#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void reverseArray(Array *arr) {
    for (int i = 0; i < arr->size / 2; i++) {
        int temp = arr->data[i];
        arr->data[i] = arr->data[arr->size - i - 1];
        arr->data[arr->size - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    initializeArray(&arr, MAX_SIZE);
    printArray(&arr);
    reverseArray(&arr);
    printArray(&arr);
    free(arr.data);
    return 0;
}