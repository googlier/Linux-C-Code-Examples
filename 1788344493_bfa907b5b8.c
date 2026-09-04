#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray(int initialCapacity) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initialCapacity * sizeof(int));
    array->size = 0;
    array->capacity = initialCapacity;
    return array;
}

void add(DynamicArray *array, int value) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->data = (int*)realloc(array->data, array->capacity * sizeof(int));
    }
    array->data[array->size++] = value;
}

void shuffle(DynamicArray *array) {
    srand(time(0));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int main() {
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add(array, i + 1);
    }
    shuffle(array);
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
    free(array->data);
    free(array);
    return 0;
}