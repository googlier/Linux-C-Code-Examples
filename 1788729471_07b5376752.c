#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

void initializeArray(DynamicArray *arr) {
    arr->size = ARRAY_SIZE;
    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void sortArray(DynamicArray *arr) {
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

void printArray(DynamicArray *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initializeArray(&arr);
    printf("Original Array: \n");
    printArray(&arr);
    sortArray(&arr);
    printf("Sorted Array: \n");
    printArray(&arr);
    return 0;
}