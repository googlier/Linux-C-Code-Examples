#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = malloc(sizeof(DynamicArray));
    array->data = malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void insert(DynamicArray *array, int value) {
    array->data[array->size++] = value;
}

void printArray(DynamicArray *array) {
    for(int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);

    for(int i = 0; i < ARRAY_SIZE; i++) {
        insert(array, rand() % 100);
    }

    printArray(array);

    destroyDynamicArray(array);

    return 0;
}