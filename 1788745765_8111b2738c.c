#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initializeArray(Array *arr) {
    arr->count = 0;
}

void addElement(Array *arr, int element) {
    if (arr->count < ARRAY_SIZE) {
        arr->data[arr->count++] = element;
    }
}

int findElement(Array *arr, int element) {
    for (int i = 0; i < arr->count; i++) {
        if (arr->data[i] == element) {
            return i;
        }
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

    printf("Original Array: ");
    printArray(&myArray);

    int searchElement = rand() % 100;
    int index = findElement(&myArray, searchElement);

    if (index != -1) {
        printf("Element %d found at index %d\n", searchElement, index);
    } else {
        printf("Element %d not found in the array\n", searchElement);
    }

    return 0;
}