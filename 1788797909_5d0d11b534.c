#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

Array createArray(int size) {
    Array arr;
    arr.elements = (int *)malloc(size * sizeof(int));
    arr.size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr.elements[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.elements[i]);
    }
    printf("\n");
}

void insertSort(Array *arr) {
    for (int i = 1; i < arr->size; i++) {
        int key = arr->elements[i];
        int j = i - 1;
        while (j >= 0 && arr->elements[j] > key) {
            arr->elements[j + 1] = arr->elements[j];
            j--;
        }
        arr->elements[j + 1] = key;
    }
}

int main() {
    Array arr = createArray(ARRAY_SIZE);
    printf("Original Array:\n");
    printArray(arr);
    insertSort(&arr);
    printf("Sorted Array:\n");
    printArray(arr);
    free(arr.elements);
    return 0;
}