#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray(int initialCapacity) {
    DynamicArray *array = (DynamicArray*) malloc(sizeof(DynamicArray));
    array->nodes = (Node*) malloc(initialCapacity * sizeof(Node));
    array->size = 0;
    array->capacity = initialCapacity;
    return array;
}

void add(DynamicArray *array, int data) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->nodes = (Node*) realloc(array->nodes, array->capacity * sizeof(Node));
    }
    array->nodes[array->size].data = data;
    array->size++;
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->nodes[i].data);
    }
    printf("\n");
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->nodes);
    free(array);
}

int main() {
    srand(time(NULL));

    DynamicArray *array = createDynamicArray(10);

    for (int i = 0; i < 20; i++) {
        add(array, rand() % 100);
    }

    printArray(array);

    destroyDynamicArray(array);

    return 0;
}