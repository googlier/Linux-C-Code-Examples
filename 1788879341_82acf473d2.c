#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int array[MAX];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < MAX) {
        arr->array[arr->size++] = value;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void sortArray(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->array[i] > arr->array[j]) {
                int temp = arr->array[i];
                arr->array[i] = arr->array[j];
                arr->array[j] = temp;
            }
        }
    }
}

int main() {
    Array arr;
    initArray(&arr);

    srand(time(0));
    for (int i = 0; i < 20; i++) {
        addElement(&arr, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&arr);

    sortArray(&arr);

    printf("Sorted Array: ");
    printArray(&arr);

    return 0;
}