#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void sortArray(Array *arr) {
    int temp;
    for(int i = 0; i < arr->size - 1; i++) {
        for(int j = 0; j < arr->size - i - 1; j++) {
            if(arr->array[j] > arr->array[j+1]) {
                temp = arr->array[j];
                arr->array[j] = arr->array[j+1];
                arr->array[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *arr = createArray(ARRAY_SIZE);
    fillArray(arr);
    printf("Original Array: ");
    printArray(arr);
    sortArray(arr);
    printf("Sorted Array: ");
    printArray(arr);
    free(arr->array);
    free(arr);
    return 0;
}