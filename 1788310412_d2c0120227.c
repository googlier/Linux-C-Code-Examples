#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    int data[MAX_LEN];
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->size = 0;
    return arr;
}

void addElement(DynamicArray* arr, int value) {
    if (arr->size < MAX_LEN) {
        arr->data[arr->size++] = value;
    }
}

void printArray(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroyDynamicArray(DynamicArray* arr) {
    free(arr);
}

int main() {
    DynamicArray* arr = createDynamicArray();

    for (int i = 0; i < 10; i++) {
        addElement(arr, rand() % 100);
    }

    printArray(arr);

    destroyDynamicArray(arr);

    return 0;
}