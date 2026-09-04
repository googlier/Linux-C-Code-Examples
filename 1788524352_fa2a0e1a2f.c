#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void initializeArray(Array *arr) {
    srand(time(0));
    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    arr->length = ARRAY_SIZE;
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    for(int i = 0; i < arr->length - 1; i++) {
        for(int j = 0; j < arr->length - i - 1; j++) {
            if(arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array myArray;
    initializeArray(&myArray);
    printf("Original Array: ");
    printArray(&myArray);
    bubbleSort(&myArray);
    printf("Sorted Array: ");
    printArray(&myArray);
    return 0;
}