#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *arr) {
    arr->size = 0;
}

int addElement(DynamicArray *arr, int element) {
    if (arr->size >= MAX_SIZE) {
        return -1; // Overflow
    }
    arr->data[arr->size++] = element;
    return 0;
}

int removeElement(DynamicArray *arr, int element) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == element) {
            for (int j = i; j < arr->size - 1; j++) {
                arr->data[j] = arr->data[j + 1];
            }
            arr->size--;
            return 0;
        }
    }
    return -1; // Element not found
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    initArray(&arr);

    for (int i = 0; i < 10; i++) {
        addElement(&arr, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&arr);

    removeElement(&arr, arr.data[rand() % arr.size]);

    printf("Array after removal: ");
    printArray(&arr);

    return 0;
}