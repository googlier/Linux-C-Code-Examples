#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* elements;
    int size;
    int capacity;
} Array;

void initArray(Array* array, int initialCapacity) {
    array->elements = (Node*)malloc(initialCapacity * sizeof(Node));
    array->size = 0;
    array->capacity = initialCapacity;
}

void insertArray(Array* array, Node element) {
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->elements = (Node*)realloc(array->elements, array->capacity * sizeof(Node));
    }
    array->elements[array->size++] = element;
}

void freeArray(Array* array) {
    free(array->elements);
}

void shuffleArray(Array* array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node temp = array->elements[i];
        array->elements[i] = array->elements[j];
        array->elements[j] = temp;
    }
}

int main() {
    Array array;
    initArray(&array, 10);

    Node elements[10] = {{1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}};
    for (int i = 0; i < 10; i++) {
        insertArray(&array, elements[i]);
    }

    shuffleArray(&array);

    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.elements[i].data);
    }
    printf("\n");

    freeArray(&array);
    return 0;
}