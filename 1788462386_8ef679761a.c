#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int size;
    int *elements;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*) malloc(sizeof(Array));
    arr->size = size;
    arr->elements = (int*) malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
    return arr;
}

void destroyArray(Array *arr) {
    free(arr->elements);
    free(arr);
}

void printArray(Array *arr) {
    printf("[");
    for(int i = 0; i < arr->size; i++) {
        printf("%d", arr->elements[i]);
        if(i < arr->size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void bubbleSort(Array *arr) {
    int n = arr->size;
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(arr->elements[j] > arr->elements[j+1]) {
                int temp = arr->elements[j];
                arr->elements[j] = arr->elements[j+1];
                arr->elements[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array *arr = createArray(10);
    printArray(arr);
    bubbleSort(arr);
    printf("Sorted array: ");
    printArray(arr);
    destroyArray(arr);
    return 0;
}