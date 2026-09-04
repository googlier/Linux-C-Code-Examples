#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int* data;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(sizeof(int) * SIZE);
    arr->size = 0;
    arr->capacity = SIZE;
    return arr;
}

void destroyDynamicArray(DynamicArray* arr) {
    free(arr->data);
    free(arr);
}

void addElement(DynamicArray* arr, int element) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->data = (int*)realloc(arr->data, sizeof(int) * arr->capacity);
    }
    arr->data[arr->size++] = element;
}

int getElement(DynamicArray* arr, int index) {
    if (index < 0 || index >= arr->size) {
        return -1; // Invalid index
    }
    return arr->data[index];
}

void removeElement(DynamicArray* arr, int index) {
    if (index < 0 || index >= arr->size) {
        return; // Invalid index
    }
    for (int i = index; i < arr->size - 1; i++) {
        arr->data[i] = arr->data[i + 1];
    }
    arr->size--;
}

void printArray(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    DynamicArray* arr = createDynamicArray();

    for (int i = 0; i < 20; i++) {
        addElement(arr, rand() % 100);
    }

    printf("Original array: ");
    printArray(arr);

    removeElement(arr, rand() % arr->size);
    printf("Array after removal: ");
    printArray(arr);

    destroyDynamicArray(arr);

    return 0;
}