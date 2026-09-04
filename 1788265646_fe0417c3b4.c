#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} DynamicArray;

void init(DynamicArray *arr, int initial_capacity) {
    arr->elements = (Node *)malloc(initial_capacity * sizeof(Node));
    arr->size = 0;
    arr->capacity = initial_capacity;
}

void push(DynamicArray *arr, int value) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->elements = (Node *)realloc(arr->elements, arr->capacity * sizeof(Node));
    }
    arr->elements[arr->size].data = value;
    arr->size++;
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray arr;
    init(&arr, 5);

    for (int i = 0; i < 10; i++) {
        push(&arr, rand() % 100);
    }

    printArray(&arr);

    free(arr.elements);
    return 0;
}