#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initializeArray(Array *arr) {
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

void printArray(Array *arr) {
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array myArray;
    initializeArray(&myArray);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&myArray, rand() % 100);
    }

    printf("Array elements: ");
    printArray(&myArray);

    int index = rand() % ARRAY_SIZE;
    printf("Element at index %d: %d\n", index, getElement(&myArray, index));

    return 0;
}