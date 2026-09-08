#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int initialSize) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initialSize * sizeof(int));
    array->size = initialSize;
    return array;
}

void resizeDynamicArray(DynamicArray *array, int newSize) {
    array->data = (int*)realloc(array->data, newSize * sizeof(int));
    array->size = newSize;
}

void addElement(DynamicArray *array, int element) {
    if (array->size == 0) {
        resizeDynamicArray(array, 1);
    }
    array->data[array->size - 1] = element;
    array->size++;
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(0);
    for (int i = 0; i < 20; i++) {
        addElement(array, rand() % MAX_NUM);
    }
    printArray(array);
    free(array->data);
    free(array);
    return 0;
}