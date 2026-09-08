#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initArray(Array *arr) {
    arr->count = 0;
}

void addElement(Array *arr, int value) {
    if (arr->count < ARRAY_SIZE) {
        arr->data[arr->count++] = value;
    }
}

int getElement(Array *arr, int index) {
    if (index >= 0 && index < arr->count) {
        return arr->data[index];
    }
    return -1;
}

void sortArray(Array *arr) {
    for (int i = 0; i < arr->count - 1; i++) {
        for (int j = 0; j < arr->count - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&arr, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&arr);

    sortArray(&arr);

    printf("Sorted Array: ");
    printArray(&arr);

    return 0;
}