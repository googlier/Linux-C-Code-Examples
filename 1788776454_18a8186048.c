#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node **elements;
    int size;
    int capacity;
} DynamicArray;

void dynamicArrayInit(DynamicArray *array, int initialCapacity) {
    array->elements = (Node **)malloc(initialCapacity * sizeof(Node *));
    array->size = 0;
    array->capacity = initialCapacity;
}

void dynamicArrayAdd(DynamicArray *array, Node *element) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->elements = (Node **)realloc(array->elements, array->capacity * sizeof(Node *));
    }
    array->elements[array->size++] = element;
}

Node* dynamicArrayGet(DynamicArray *array, int index) {
    if (index >= 0 && index < array->size) {
        return array->elements[index];
    }
    return NULL;
}

void dynamicArrayFree(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        free(array->elements[i]);
    }
    free(array->elements);
}

int main() {
    srand(time(NULL));
    DynamicArray array;
    dynamicArrayInit(&array, 2);

    for (int i = 0; i < 10; i++) {
        Node *node = (Node *)malloc(sizeof(Node));
        node->value = rand() % 100;
        dynamicArrayAdd(&array, node);
    }

    for (int i = 0; i < array.size; i++) {
        Node *node = dynamicArrayGet(&array, i);
        printf("Node %d: Value = %d\n", i, node->value);
    }

    dynamicArrayFree(&array);
    return 0;
}