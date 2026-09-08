#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void fillArray(Array *arr) {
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
    Array *newArr = (Array*)malloc(sizeof(Array));
    for (int i = 0; i < SIZE; i++) {
        newArr->data[i] = arr->data[i];
    }
    return newArr;
}

int main() {
    srand(time(NULL));
    Array original;
    fillArray(&original);
    printf("Original Array: ");
    printArray(&original);

    Array *cloned = cloneArray(&original);
    printf("Cloned Array: ");
    printArray(cloned);

    free(cloned);

    return 0;
}