#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* array;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int capacity) {
    arr->array = (Node*)malloc(capacity * sizeof(Node));
    arr->size = 0;
    arr->capacity = capacity;
}

void insert(Array* arr, int data) {
    if (arr->size >= arr->capacity) {
        arr->capacity *= 2;
        arr->array = (Node*)realloc(arr->array, arr->capacity * sizeof(Node));
    }
    arr->array[arr->size].data = data;
    arr->size++;
}

void shuffleArray(Array* arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node temp = arr->array[i];
        arr->array[i] = arr->array[j];
        arr->array[j] = temp;
    }
}

int main() {
    Array arr;
    initArray(&arr, 10);
    insert(&arr, 1);
    insert(&arr, 2);
    insert(&arr, 3);
    insert(&arr, 4);
    insert(&arr, 5);
    shuffleArray(&arr);
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.array[i].data);
    }
    printf("\n");
    free(arr.array);
    return 0;
}