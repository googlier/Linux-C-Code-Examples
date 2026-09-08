#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void populateArray(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* cloneArray(Array *arr) {
    Array *newArr = (Array *)malloc(sizeof(Array));
    for (int i = 0; i < SIZE; i++) {
        newArr->data[i] = arr->data[i];
    }
    return newArr;
}

int main() {
    Array originalArray;
    populateArray(&originalArray);
    printf("Original Array: ");
    printArray(&originalArray);

    Array *clonedArray = cloneArray(&originalArray);
    printf("Cloned Array: ");
    printArray(clonedArray);

    free(clonedArray);
    return 0;
}