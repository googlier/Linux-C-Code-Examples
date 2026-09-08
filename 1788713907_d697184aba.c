#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *arr) {
    arr->size = 0;
}

void addElement(DynamicArray *arr, int element) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = element;
    }
}

void sortArray(DynamicArray *arr) {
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
    DynamicArray arr;
    initArray(&arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&arr, rand() % 100);
    }

    sortArray(&arr);

    printf("Sorted Array: ");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    return 0;
}