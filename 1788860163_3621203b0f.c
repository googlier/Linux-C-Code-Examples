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

void reverseArray(Array *arr) {
    int start = 0;
    int end = SIZE - 1;
    while (start < end) {
        int temp = arr->data[start];
        arr->data[start] = arr->data[end];
        arr->data[end] = temp;
        start++;
        end--;
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    fillArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    reverseArray(&arr);
    printf("Reversed Array: ");
    printArray(&arr);
    return 0;
}