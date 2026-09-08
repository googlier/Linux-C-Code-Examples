#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyDynamicArray(DynamicArray* array) {
    free(array->data);
    free(array);
}

void insert(DynamicArray* array, int index, int value) {
    if (index < 0 || index > array->size) {
        return;
    }
    int* newData = (int*)realloc(array->data, (array->size + 1) * sizeof(int));
    if (newData == NULL) {
        return;
    }
    array->data = newData;
    for (int i = array->size; i > index; i--) {
        array->data[i] = array->data[i - 1];
    }
    array->data[index] = value;
    array->size++;
}

int main() {
    srand(time(NULL));
    DynamicArray* array = createDynamicArray(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(array, i, rand() % 100);
    }
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
    destroyDynamicArray(array);
    return 0;
}