#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int count;
    int capacity;
} Array;

void array_init(Array* arr) {
    arr->nodes = NULL;
    arr->count = 0;
    arr->capacity = 0;
}

void array_append(Array* arr, int value) {
    if (arr->count >= arr->capacity) {
        arr->capacity = (arr->capacity == 0) ? 1 : arr->capacity * 2;
        arr->nodes = (Node*)realloc(arr->nodes, arr->capacity * sizeof(Node));
    }
    arr->nodes[arr->count].data = value;
    arr->count++;
}

void array_print(Array* arr) {
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", arr->nodes[i].data);
    }
    printf("\n");
}

void array_free(Array* arr) {
    free(arr->nodes);
    arr->nodes = NULL;
    arr->count = 0;
    arr->capacity = 0;
}

int main() {
    srand(time(NULL));
    Array arr;
    array_init(&arr);

    for (int i = 0; i < 10; i++) {
        array_append(&arr, rand() % 100);
    }

    array_print(&arr);

    array_free(&arr);

    return 0;
}