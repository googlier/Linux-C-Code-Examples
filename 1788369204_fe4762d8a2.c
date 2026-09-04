#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node **array;
    int size;
    int capacity;
} Array;

Array* createArray(int capacity) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (Node**)malloc(capacity * sizeof(Node*));
    arr->size = 0;
    arr->capacity = capacity;
    return arr;
}

void addElement(Array *arr, Node *element) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->array = (Node**)realloc(arr->array, arr->capacity * sizeof(Node*));
    }
    arr->array[arr->size++] = element;
}

Node* getElement(Array *arr, int index) {
    if (index >= 0 && index < arr->size) {
        return arr->array[index];
    }
    return NULL;
}

void destroyArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        free(arr->array[i]);
    }
    free(arr->array);
    free(arr);
}

int main() {
    srand(time(NULL));
    Array *arr = createArray(5);

    for (int i = 0; i < 10; i++) {
        Node *node = (Node*)malloc(sizeof(Node));
        node->data = rand() % 100;
        addElement(arr, node);
    }

    for (int i = 0; i < arr->size; i++) {
        Node *node = getElement(arr, i);
        printf("Element at index %d: %d\n", i, node->data);
    }

    destroyArray(arr);
    return 0;
}