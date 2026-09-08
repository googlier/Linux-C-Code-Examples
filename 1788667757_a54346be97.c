#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void populateArray(Array *arr) {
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

void reverseArray(Array *arr) {
    int temp;
    for (int i = 0; i < SIZE / 2; i++) {
        temp = arr->data[i];
        arr->data[i] = arr->data[SIZE - 1 - i];
        arr->data[SIZE - 1 - i] = temp;
    }
}

int main() {
    srand(time(0));
    Array arr;
    populateArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    reverseArray(&arr);
    printf("Reversed Array: ");
    printArray(&arr);
    return 0;
}