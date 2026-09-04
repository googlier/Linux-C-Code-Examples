#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} Array;

void initArray(Array *arr, int capacity) {
    arr->elements = (Node *)malloc(capacity * sizeof(Node));
    arr->size = 0;
    arr->capacity = capacity;
}

void addElement(Array *arr, Node element) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->elements = (Node *)realloc(arr->elements, arr->capacity * sizeof(Node));
    }
    arr->elements[arr->size++] = element;
}

Node getElement(Array *arr, int index) {
    if (index < 0 || index >= arr->size) {
        printf("Invalid index\n");
        exit(1);
    }
    return arr->elements[index];
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr, 10);

    for (int i = 0; i < 15; i++) {
        Node node;
        node.value = rand() % 100;
        addElement(&arr, node);
    }

    for (int i = 0; i < arr.size; i++) {
        Node node = getElement(&arr, i);
        printf("%d ", node.value);
    }

    free(arr.elements);
    return 0;
}