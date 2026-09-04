#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(initialSize * sizeof(int));
    arr->size = initialSize;
    return arr;
}

void destroyDynamicArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void addElement(DynamicArray *arr, int value) {
    if (arr->size == 0) {
        arr->data = (int*)realloc(arr->data, sizeof(int));
        arr->size = 1;
    } else {
        arr->data = (int*)realloc(arr->data, (arr->size + 1) * sizeof(int));
        arr->size++;
    }
    arr->data[arr->size - 1] = value;
}

int getElement(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        return -1; // Return an error value for invalid index
    }
    return arr->data[index];
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = createDynamicArray(0);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(arr, rand() % 100);
    }

    printf("Random Element at index 50: %d\n", getElement(arr, 50));

    destroyDynamicArray(arr);
    return 0;
}