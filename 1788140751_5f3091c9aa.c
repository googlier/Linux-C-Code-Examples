```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = 0;
    return arr;
}

void destroyDynamicArray(DynamicArray* arr) {
    free(arr->data);
    free(arr);
}

void addElement(DynamicArray* arr, int element) {
    if (arr->size >= ARRAY_SIZE) {
        printf("Array is full\n");
        return;
    }
    arr->data[arr->size++] = element;
}

void shuffleArray(DynamicArray* arr) {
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
    DynamicArray* arr = createDynamicArray();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(arr, i);
    }
    printf("Original array: ");
    printArray(arr);
    shuffleArray(arr);
    printf("Shuffled array: ");
    printArray(arr);
    destroyDynamicArray(arr);
    return 0;
}
```