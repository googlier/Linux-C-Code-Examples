#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} Array;

void initArray(Array *arr) {
    arr->nodes = (Node *)malloc(sizeof(Node) * 10);
    arr->size = 0;
    arr->capacity = 10;
}

void addToArray(Array *arr, int value) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->nodes = (Node *)realloc(arr->nodes, sizeof(Node) * arr->capacity);
    }
    arr->nodes[arr->size].data = value;
    arr->size++;
}

void displayArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addToArray(&arr, rand() % 100);
    }

    displayArray(&arr);

    free(arr.nodes);
    return 0;
}