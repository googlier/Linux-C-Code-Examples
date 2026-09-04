#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int capacity;
} Array;

Array createArray(int capacity) {
    Array arr;
    arr.data = (int *)malloc(capacity * sizeof(int));
    arr.capacity = capacity;
    return arr;
}

void addElement(Array *arr, int value) {
    if (arr->data == NULL) {
        arr->data = (int *)malloc(SIZE * sizeof(int));
        arr->capacity = SIZE;
    }
    if (arr->data[arr->capacity - 1] != '\0') {
        arr->data = (int *)realloc(arr->data, (arr->capacity + SIZE) * sizeof(int));
        arr->capacity += SIZE;
    }
    arr->data[arr->capacity - 1] = value;
}

void printArray(Array arr) {
    for (int i = 0; i < arr.capacity; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void destroyArray(Array *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->capacity = 0;
}

int main() {
    srand(time(0));
    Array arr = createArray(0);
    for (int i = 0; i < 20; i++) {
        addElement(&arr, rand() % 100);
    }
    printArray(arr);
    destroyArray(&arr);
    return 0;
}