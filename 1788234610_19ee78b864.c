#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

void fillArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroyArray(Array *arr) {
    free(arr->data);
    free(arr);
}

void bubbleSort(Array *arr) {
    for(int i = 0; i < arr->size - 1; i++) {
        for(int j = 0; j < arr->size - i - 1; j++) {
            if(arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array *arr = createArray(SIZE);
    fillArray(arr);
    printf("Original array: ");
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted array: ");
    printArray(arr);
    destroyArray(arr);
    return 0;
}