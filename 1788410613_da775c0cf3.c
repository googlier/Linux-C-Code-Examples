#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    array->size = 0;
    return array;
}

void addElement(DynamicArray *array, int element) {
    array->data[array->size++] = element;
}

int findMax(DynamicArray *array) {
    int max = array->data[0];
    for (int i = 1; i < array->size; i++) {
        if (array->data[i] > max) {
            max = array->data[i];
        }
    }
    return max;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, rand() % 1000);
    }
    int max = findMax(array);
    printf("Max element: %d\n", max);
    destroyDynamicArray(array);
    return 0;
}