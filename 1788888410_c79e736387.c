#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void insert(DynamicArray *array, int value) {
    array->data[array->size++] = value;
}

int* linearSearch(DynamicArray *array, int target) {
    for (int i = 0; i < array->size; i++) {
        if (array->data[i] == target) {
            return &array->data[i];
        }
    }
    return NULL;
}

int main() {
    srand(time(0));
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(array, rand() % 10000);
    }

    int target = rand() % 10000;
    int *result = linearSearch(array, target);

    if (result != NULL) {
        printf("Element %d found at index %ld\n", target, result - array->data);
    } else {
        printf("Element %d not found\n", target);
    }

    destroyDynamicArray(array);
    return 0;
}