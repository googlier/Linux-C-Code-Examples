#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* arr;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int capacity) {
    arr->arr = (Node*)malloc(capacity * sizeof(Node));
    arr->size = 0;
    arr->capacity = capacity;
}

void add(Array* arr, int data) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->arr = (Node*)realloc(arr->arr, arr->capacity * sizeof(Node));
    }
    arr->arr[arr->size].data = data;
    arr->size++;
}

void shuffleArray(Array* arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node temp = arr->arr[i];
        arr->arr[i] = arr->arr[j];
        arr->arr[j] = temp;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->arr[i].data);
    }
    printf("\n");
}

int main() {
    Array arr;
    initArray(&arr, 10);

    for (int i = 0; i < 15; i++) {
        add(&arr, i);
    }

    shuffleArray(&arr);

    printArray(&arr);

    free(arr.arr);
    return 0;
}