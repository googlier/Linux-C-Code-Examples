#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} DynamicArray;

DynamicArray* createArray() {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->size = 0;
    return arr;
}

void insert(DynamicArray* arr, int value) {
    if (arr->size >= SIZE) {
        printf("Array is full\n");
        return;
    }
    arr->data[arr->size++] = value;
}

void shuffle(DynamicArray* arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray* arr = createArray();
    for (int i = 0; i < SIZE; i++) {
        insert(arr, i + 1);
    }
    printf("Original array: ");
    printArray(arr);
    shuffle(arr);
    printf("Shuffled array: ");
    printArray(arr);
    free(arr);
    return 0;
}