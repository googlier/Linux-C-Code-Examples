#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int capacity) {
    arr->nodes = (Node*)malloc(capacity * sizeof(Node));
    arr->size = 0;
    arr->capacity = capacity;
}

void push(Array* arr, int data) {
    if (arr->size >= arr->capacity) {
        arr->capacity *= 2;
        arr->nodes = (Node*)realloc(arr->nodes, arr->capacity * sizeof(Node));
    }
    arr->nodes[arr->size].data = data;
    arr->size++;
}

int pop(Array* arr) {
    if (arr->size == 0) {
        return -1;
    }
    int data = arr->nodes[arr->size - 1].data;
    arr->size--;
    return data;
}

void freeArray(Array* arr) {
    free(arr->nodes);
    arr->nodes = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

void swap(Node* a, Node* b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Node* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].data > arr[j + 1].data) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr, 5);

    for (int i = 0; i < 10; i++) {
        push(&arr, rand() % 100);
    }

    printf("Original array:\n");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.nodes[i].data);
    }
    printf("\n");

    bubbleSort(arr.nodes, arr.size);

    printf("Sorted array:\n");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.nodes[i].data);
    }
    printf("\n");

    freeArray(&arr);

    return 0;
}