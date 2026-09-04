#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int count;
    int capacity;
} DynamicArray;

void initDynamicArray(DynamicArray* arr, int initialCapacity) {
    arr->nodes = (Node*)malloc(initialCapacity * sizeof(Node));
    arr->count = 0;
    arr->capacity = initialCapacity;
}

void addNode(DynamicArray* arr, int value) {
    if (arr->count == arr->capacity) {
        arr->capacity *= 2;
        arr->nodes = (Node*)realloc(arr->nodes, arr->capacity * sizeof(Node));
    }
    arr->nodes[arr->count].data = value;
    arr->count++;
}

void printArray(DynamicArray* arr) {
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", arr->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    initDynamicArray(&arr, 5);

    for (int i = 0; i < 10; i++) {
        addNode(&arr, rand() % 100);
    }

    printArray(&arr);

    free(arr.nodes);
    return 0;
}