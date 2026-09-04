#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *elements;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->elements = (int*)malloc(size * sizeof(int));
    return arr;
}

void fillArrayRandomly(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void sortArray(Array *arr) {
    for(int i = 0; i < arr->size - 1; i++) {
        for(int j = 0; j < arr->size - i - 1; j++) {
            if(arr->elements[j] > arr->elements[j + 1]) {
                int temp = arr->elements[j];
                arr->elements[j] = arr->elements[j + 1];
                arr->elements[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    Array *arr = createArray(size);
    fillArrayRandomly(arr);
    printf("Original Array:\n");
    printArray(arr);
    sortArray(arr);
    printf("Sorted Array:\n");
    printArray(arr);
    free(arr->elements);
    free(arr);
    return 0;
}