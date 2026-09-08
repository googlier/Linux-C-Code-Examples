#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *array;
    int size;
    int capacity;
} Array;

Array* createArray(int capacity) {
    Array *arr = (Array*) malloc(sizeof(Array));
    arr->array = (Node*) malloc(capacity * sizeof(Node));
    arr->size = 0;
    arr->capacity = capacity;
    return arr;
}

void add(Array *arr, int data) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->array = (Node*) realloc(arr->array, arr->capacity * sizeof(Node));
    }
    arr->array[arr->size].data = data;
    arr->size++;
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array *arr = createArray(5);
    for (int i = 0; i < 10; i++) {
        add(arr, rand() % 100);
    }
    printArray(arr);
    free(arr->array);
    free(arr);
    return 0;
}