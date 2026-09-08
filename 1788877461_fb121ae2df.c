#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Array;

Array createArray(int size) {
    Array arr;
    arr.size = size;
    for (int i = 0; i < size; i++) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void bubbleSort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array arr = createArray(10);
    printf("Original Array: ");
    printArray(arr);
    bubbleSort(&arr);
    printf("Sorted Array: ");
    printArray(arr);
    return 0;
}