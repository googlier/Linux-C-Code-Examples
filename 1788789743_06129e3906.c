#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int capacity) {
    arr->nodes = (Node**)malloc(capacity * sizeof(Node*));
    arr->size = 0;
    arr->capacity = capacity;
}

void insert(Array* arr, int data) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->nodes = (Node**)realloc(arr->nodes, arr->capacity * sizeof(Node*));
    }
    arr->nodes[arr->size++] = (Node*)malloc(sizeof(Node));
    arr->nodes[arr->size - 1]->data = data;
}

void display(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->nodes[i]->data);
    }
    printf("\n");
}

void freeArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        free(arr->nodes[i]);
    }
    free(arr->nodes);
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr, 5);

    for (int i = 0; i < 10; i++) {
        insert(&arr, rand() % 100);
    }

    display(&arr);

    freeArray(&arr);

    return 0;
}