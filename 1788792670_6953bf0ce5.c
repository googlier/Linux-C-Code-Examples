#include <stdio.h>
#include <stdlib.h>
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

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initArray(&arr);

    for (int i = 0; i < 20; i++) {
        int element = rand() % 100;
        if (addElement(&arr, element) == -1) {
            printf("Array is full!\n");
            break;
        }
    }

    printArray(&arr);

    return 0;
}