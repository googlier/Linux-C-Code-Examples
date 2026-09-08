#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node** elements;
    int size;
    int capacity;
} Array;

Array* createArray() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->elements = (Node**)malloc(4 * sizeof(Node*));
    arr->size = 0;
    arr->capacity = 4;
    return arr;
}

void resizeArray(Array* arr) {
    arr->capacity *= 2;
    arr->elements = (Node**)realloc(arr->elements, arr->capacity * sizeof(Node*));
}

void insertArray(Array* arr, int value) {
    if (arr->size == arr->capacity) {
        resizeArray(arr);
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    arr->elements[arr->size++] = newNode;
}

int findMax(Array* arr) {
    int max = arr->elements[0]->value;
    for (int i = 1; i < arr->size; i++) {
        if (arr->elements[i]->value > max) {
            max = arr->elements[i]->value;
        }
    }
    return max;
}

int main() {
    srand(time(0));
    Array* arr = createArray();
    for (int i = 0; i < 10; i++) {
        insertArray(arr, rand() % 100);
    }
    int max = findMax(arr);
    printf("Max value: %d\n", max);
    for (int i = 0; i < arr->size; i++) {
        free(arr->elements[i]);
    }
    free(arr->elements);
    free(arr);
    return 0;
}