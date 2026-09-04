#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->nodes = (Node*)malloc(10 * sizeof(Node));
    array->size = 0;
    array->capacity = 10;
    return array;
}

void addNode(DynamicArray* array, int data) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->nodes = (Node*)realloc(array->nodes, array->capacity * sizeof(Node));
    }
    array->nodes[array->size].data = data;
    array->size++;
}

void printArray(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->nodes[i].data);
    }
    printf("\n");
}

void freeDynamicArray(DynamicArray* array) {
    free(array->nodes);
    free(array);
}

int main() {
    DynamicArray* array = createDynamicArray();
    addNode(array, 10);
    addNode(array, 20);
    addNode(array, 30);
    printArray(array);
    freeDynamicArray(array);
    return 0;
}