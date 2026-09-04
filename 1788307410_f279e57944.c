#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createArray(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void freeArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void sortArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->data[i] > arr->data[j]) {
                int temp = arr->data[i];
                arr->data[i] = arr->data[j];
                arr->data[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = createArray(10);
    printArray(arr);
    sortArray(arr);
    printArray(arr);
    freeArray(arr);
    return 0;
}