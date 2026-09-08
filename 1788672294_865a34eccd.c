#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
    int capacity;
} DynamicArray;

DynamicArray *createDynamicArray(int capacity) {
    DynamicArray *array = (DynamicArray *)malloc(sizeof(DynamicArray));
    array->data = (int *)malloc(capacity * sizeof(int));
    array->size = 0;
    array->capacity = capacity;
    return array;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void resizeDynamicArray(DynamicArray *array) {
    array->capacity *= 2;
    array->data = (int *)realloc(array->data, array->capacity * sizeof(int));
}

void addElement(DynamicArray *array, int value) {
    if (array->size == array->capacity) {
        resizeDynamicArray(array);
    }
    array->data[array->size++] = value;
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(SIZE);

    for (int i = 0; i < SIZE; i++) {
        addElement(array, rand() % 100);
    }

    printf("Dynamic Array Elements:\n");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    destroyDynamicArray(array);

    return 0;
}