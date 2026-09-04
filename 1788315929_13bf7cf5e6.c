#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArrayRandomly(Array *arr) {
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

void insertAtPosition(Array *arr, int position, int value) {
    if (position < 0 || position > arr->size) {
        printf("Invalid position\n");
        return;
    }
    arr->data = realloc(arr->data, (arr->size + 1) * sizeof(int));
    for (int i = arr->size; i > position; i--) {
        arr->data[i] = arr->data[i - 1];
    }
    arr->data[position] = value;
    arr->size++;
}

int main() {
    Array *arr = createArray(5);
    fillArrayRandomly(arr);
    printf("Original Array: ");
    printArray(arr);
    insertAtPosition(arr, 2, 50);
    printf("Array after insertion: ");
    printArray(arr);
    free(arr->data);
    free(arr);
    return 0;
}