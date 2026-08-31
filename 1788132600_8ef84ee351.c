```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                swap(&arr->data[j], &arr->data[j + 1]);
            }
        }
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array myArray;
    initArray(&myArray);

    addElement(&myArray, 5);
    addElement(&myArray, 3);
    addElement(&myArray, 8);
    addElement(&myArray, 1);
    addElement(&myArray, 2);

    bubbleSort(&myArray);

    printf("Sorted Array: ");
    printArray(&myArray);

    return 0;
}
```