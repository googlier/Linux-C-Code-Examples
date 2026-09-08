#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = SIZE;
    srand(time(NULL));
    for(int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* filterArray(Array *arr, int threshold) {
    Array *result = (Array *)malloc(sizeof(Array));
    result->size = 0;
    for(int i = 0; i < arr->size; i++) {
        if(arr->data[i] > threshold) {
            result->data[result->size] = arr->data[i];
            result->size++;
        }
    }
    return result;
}

int main() {
    Array arr;
    initArray(&arr);
    printArray(&arr);

    int threshold = 50;
    Array *filteredArr = filterArray(&arr, threshold);
    printf("Filtered Array: ");
    printArray(filteredArr);

    free(filteredArr);
    return 0;
}