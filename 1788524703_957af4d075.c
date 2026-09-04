#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void insertArray(Array *arr, int value) {
    if (arr->size < MAX) {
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

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < 10; i++) {
        insertArray(&arr, rand() % 100);
    }

    printf("Unsorted array:\n");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    bubbleSort(&arr);

    printf("Sorted array:\n");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    return 0;
}