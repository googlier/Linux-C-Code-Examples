#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Array;

void initArray(Array* array, int capacity) {
    array->nodes = (Node*)malloc(capacity * sizeof(Node));
    array->size = 0;
    array->capacity = capacity;
}

void freeArray(Array* array) {
    free(array->nodes);
}

void pushBack(Array* array, int value) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->nodes = (Node*)realloc(array->nodes, array->capacity * sizeof(Node));
    }
    array->nodes[array->size].value = value;
    array->size++;
}

void printArray(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->nodes[i].value);
    }
    printf("\n");
}

void bubbleSort(Array* array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->nodes[j].value > array->nodes[j + 1].value) {
                Node temp = array->nodes[j];
                array->nodes[j] = array->nodes[j + 1];
                array->nodes[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array array;
    initArray(&array, 5);
    for (int i = 0; i < 5; i++) {
        pushBack(&array, rand() % 100);
    }
    printf("Original Array: ");
    printArray(&array);
    bubbleSort(&array);
    printf("Sorted Array: ");
    printArray(&array);
    freeArray(&array);
    return 0;
}