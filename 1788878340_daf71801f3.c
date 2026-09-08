#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} Array;

Array* createArray(int* values, int len) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->length = len;
    for(int i = 0; i < len; i++) {
        arr->data[i] = values[i];
    }
    return arr;
}

void printArray(Array* arr) {
    for(int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void insertionSort(Array* arr) {
    for(int i = 1; i < arr->length; i++) {
        int key = arr->data[i];
        int j = i - 1;
        while(j >= 0 && arr->data[j] > key) {
            arr->data[j + 1] = arr->data[j];
            j = j - 1;
        }
        arr->data[j + 1] = key;
    }
}

int main() {
    srand(time(0));
    int values[SIZE];
    for(int i = 0; i < SIZE; i++) {
        values[i] = rand() % 100;
    }

    Array* arr = createArray(values, SIZE);
    printf("Original Array: ");
    printArray(arr);

    insertionSort(arr);

    printf("Sorted Array: ");
    printArray(arr);

    free(arr);
    return 0;
}