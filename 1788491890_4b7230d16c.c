#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

Array* createArray() {
    Array* arr = (Array*)malloc(sizeof(Array));
    srand(time(NULL));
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

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selectionSort(Array* arr) {
    for (int i = 0; i < SIZE - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < SIZE; j++) {
            if (arr->data[j] < arr->data[minIndex]) {
                minIndex = j;
            }
        }
        swap(&arr->data[minIndex], &arr->data[i]);
    }
}

int main() {
    Array* arr = createArray();
    printf("Original Array: ");
    printArray(arr);
    selectionSort(arr);
    printf("Sorted Array: ");
    printArray(arr);
    free(arr);
    return 0;
}