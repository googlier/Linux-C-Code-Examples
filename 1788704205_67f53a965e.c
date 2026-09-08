#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *arr = (DynamicArray*) malloc(sizeof(DynamicArray));
    arr->data = (int*) malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void addElement(DynamicArray *arr, int element) {
    arr->data[arr->size - 1] = element;
    arr->size++;
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("%d\n", arr->data[arr->size - 1]);
}

int main() {
    srand(time(NULL));

    DynamicArray *arr = createDynamicArray(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int random_element = rand() % 100;
        addElement(arr, random_element);
    }

    printf("Random Array: ");
    printArray(arr);

    freeDynamicArray(arr);

    return 0;
}