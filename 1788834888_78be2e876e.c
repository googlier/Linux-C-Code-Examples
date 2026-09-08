#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void insert(Array* arr, Node item) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->data = (Node*)realloc(arr->data, arr->capacity * sizeof(Node));
    }
    arr->data[arr->size++] = item;
}

Node* get(Array* arr, int index) {
    if (index < 0 || index >= arr->size) {
        return NULL;
    }
    return &arr->data[index];
}

void deleteArray(Array* arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr, 2);

    for (int i = 0; i < 10; i++) {
        Node node = {rand() % 100};
        insert(&arr, node);
    }

    for (int i = 0; i < arr.size; i++) {
        Node* node = get(&arr, i);
        if (node != NULL) {
            printf("Node at index %d: %d\n", i, node->value);
        }
    }

    deleteArray(&arr);
    return 0;
}