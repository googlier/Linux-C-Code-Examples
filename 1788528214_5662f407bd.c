#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

typedef struct {
    Array *array;
} ArrayFactory;

Array* ArrayFactory_create() {
    Array *array = (Array*)malloc(sizeof(Array));
    array->size = 0;
    return array;
}

void ArrayFactory_add(Array *array, int value) {
    if (array->size < MAX_SIZE) {
        array->data[array->size++] = value;
    }
}

int Array_get(Array *array, int index) {
    if (index >= 0 && index < array->size) {
        return array->data[index];
    }
    return -1;
}

void ArrayFactory_destroy(Array *array) {
    free(array);
}

int main() {
    srand(time(NULL));
    ArrayFactory factory;
    factory.array = ArrayFactory_create();
    for (int i = 0; i < 10; i++) {
        ArrayFactory_add(&factory, rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        printf("Element %d: %d\n", i, Array_get(factory.array, i));
    }
    ArrayFactory_destroy(factory.array);
    return 0;
}