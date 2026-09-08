#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int* elements;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray(int initialCapacity) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->elements = (int*)malloc(initialCapacity * sizeof(int));
    array->size = 0;
    array->capacity = initialCapacity;
    return array;
}

void resize(DynamicArray* array, int newCapacity) {
    array->elements = (int*)realloc(array->elements, newCapacity * sizeof(int));
    array->capacity = newCapacity;
}

void add(DynamicArray* array, int element) {
    if (array->size == array->capacity) {
        resize(array, array->capacity * 2);
    }
    array->elements[array->size++] = element;
}

void shuffle(DynamicArray* array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->elements[i];
        array->elements[i] = array->elements[j];
        array->elements[j] = temp;
    }
}

int main() {
    DynamicArray* array = createDynamicArray(5);
    for (int i = 0; i < 15; i++) {
        add(array, i);
    }
    shuffle(array);
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
    free(array->elements);
    free(array);
    return 0;
}