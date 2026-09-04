#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *array;
    int capacity;
    int size;
} Array;

void initArray(Array *array, int capacity) {
    array->array = (Node *)malloc(capacity * sizeof(Node));
    array->capacity = capacity;
    array->size = 0;
}

void insertArray(Array *array, int data) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->array = (Node *)realloc(array->array, array->capacity * sizeof(Node));
    }
    array->array[array->size].data = data;
    array->size++;
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->array[i].data);
    }
    printf("\n");
}

void destroyArray(Array *array) {
    free(array->array);
}

int main() {
    srand(time(NULL));
    Array array;
    initArray(&array, 5);

    for (int i = 0; i < 10; i++) {
        insertArray(&array, rand() % 100);
    }

    printArray(&array);

    destroyArray(&array);

    return 0;
}