#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *da = (DynamicArray*)malloc(sizeof(DynamicArray));
    da->array = (int*)malloc(size * sizeof(int));
    da->size = size;
    return da;
}

void destroyDynamicArray(DynamicArray *da) {
    free(da->array);
    free(da);
}

void insertElement(DynamicArray *da, int element, int index) {
    if (index < 0 || index > da->size) {
        printf("Invalid index\n");
        return;
    }
    for (int i = da->size; i > index; i--) {
        da->array[i] = da->array[i-1];
    }
    da->array[index] = element;
    da->size++;
}

int getElement(DynamicArray *da, int index) {
    if (index < 0 || index >= da->size) {
        printf("Invalid index\n");
        return -1;
    }
    return da->array[index];
}

int main() {
    srand(time(0));
    DynamicArray *da = createDynamicArray(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertElement(da, rand() % 100, i);
    }
    printf("Element at index 50: %d\n", getElement(da, 50));
    destroyDynamicArray(da);
    return 0;
}