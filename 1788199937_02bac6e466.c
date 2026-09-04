#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initialSize * sizeof(int));
    array->size = initialSize;
    return array;
}

void resizeDynamicArray(DynamicArray* array, int newSize) {
    array->data = (int*)realloc(array->data, newSize * sizeof(int));
    array->size = newSize;
}

void insertDynamicArray(DynamicArray* array, int value) {
    if (array->size == 0) {
        resizeDynamicArray(array, 1);
    } else if (array->size == array->size - 1) {
        resizeDynamicArray(array, array->size * 2);
    }
    array->data[array->size - 1] = value;
    array->size++;
}

void shuffleArray(int* array, int size) {
    srand(time(0));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    DynamicArray* array = createDynamicArray(0);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertDynamicArray(array, i);
    }
    shuffleArray(array->data, array->size);
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
    free(array->data);
    free(array);
    return 0;
}