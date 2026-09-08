#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

Array* createArray() {
    Array* arr = (Array*)malloc(sizeof(Array));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array* arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int* findMax(Array* arr) {
    static int max;
    max = arr->data[0];
    for (int i = 1; i < SIZE; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return &max;
}

int main() {
    srand(time(NULL));
    Array* arr = createArray();
    printf("Array: ");
    printArray(arr);
    printf("Max element: %d\n", *findMax(arr));
    free(arr);
    return 0;
}