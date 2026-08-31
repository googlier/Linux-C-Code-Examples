```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void fillArray(Array *arr) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void selectionSort(Array *arr) {
    for (int i = 0; i < SIZE - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < SIZE; j++) {
            if (arr->data[j] < arr->data[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr->data[minIndex];
        arr->data[minIndex] = arr->data[i];
        arr->data[i] = temp;
    }
}

int main() {
    Array arr;
    fillArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    selectionSort(&arr);
    printf("Sorted Array: ");
    printArray(&arr);
    return 0;
}
```