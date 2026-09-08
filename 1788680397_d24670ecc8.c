#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} ArrayStruct;

ArrayStruct* createArray(int size) {
    ArrayStruct* arr = (ArrayStruct*)malloc(sizeof(ArrayStruct));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(NULL));
    for(int i = 0; i < size; i++) {
        arr->array[i] = rand() % 100;
    }
    return arr;
}

void printArray(ArrayStruct* arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(ArrayStruct* arr) {
    for(int i = 0; i < arr->size - 1; i++) {
        for(int j = 0; j < arr->size - i - 1; j++) {
            if(arr->array[j] > arr->array[j + 1]) {
                swap(&arr->array[j], &arr->array[j + 1]);
            }
        }
    }
}

int main() {
    int size = 10;
    ArrayStruct* arr = createArray(size);
    printf("Original array:\n");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted array:\n");
    printArray(arr);
    free(arr->array);
    free(arr);
    return 0;
}