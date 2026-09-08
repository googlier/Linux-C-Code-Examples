#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int count;
} Array;

typedef struct {
    Array* array;
} ArrayFactory;

void initArray(Array* array, int size) {
    array->nodes = (Node*)malloc(size * sizeof(Node));
    array->count = size;
}

void destroyArray(Array* array) {
    free(array->nodes);
}

void fillArray(Array* array) {
    for (int i = 0; i < array->count; i++) {
        array->nodes[i].value = rand() % 100;
    }
}

void printArray(Array* array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->nodes[i].value);
    }
    printf("\n");
}

ArrayFactory* createArrayFactory() {
    ArrayFactory* factory = (ArrayFactory*)malloc(sizeof(ArrayFactory));
    factory->array = (Array*)malloc(sizeof(Array));
    initArray(factory->array, SIZE);
    return factory;
}

void destroyArrayFactory(ArrayFactory* factory) {
    destroyArray(factory->array);
    free(factory->array);
    free(factory);
}

int main() {
    srand(time(NULL));
    ArrayFactory* factory = createArrayFactory();
    fillArray(factory->array);
    printArray(factory->array);
    destroyArrayFactory(factory);
    return 0;
}