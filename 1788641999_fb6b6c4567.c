#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* data;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int initialCapacity) {
    arr->data = (Node*)malloc(initialCapacity * sizeof(Node));
    arr->size = 0;
    arr->capacity = initialCapacity;
}

void resizeArray(Array* arr, int newCapacity) {
    Node* newData = (Node*)realloc(arr->data, newCapacity * sizeof(Node));
    if (newData) {
        arr->data = newData;
        arr->capacity = newCapacity;
    }
}

void addElement(Array* arr, Node element) {
    if (arr->size == arr->capacity) {
        resizeArray(arr, arr->capacity * 2);
    }
    arr->data[arr->size++] = element;
}

Node getElement(Array* arr, int index) {
    return arr->data[index];
}

void freeArray(Array* arr) {
    free(arr->data);
}

int main() {
    Array arr;
    initArray(&arr, 2);

    Node element1 = {10};
    Node element2 = {20};
    Node element3 = {30};

    addElement(&arr, element1);
    addElement(&arr, element2);
    addElement(&arr, element3);

    printf("Element at index 1: %d\n", getElement(&arr, 1).value);

    freeArray(&arr);
    return 0;
}