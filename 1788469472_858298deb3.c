#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} DynamicArray;

void init(DynamicArray *arr) {
    arr->size = 0;
}

void insert(DynamicArray *arr, int value) {
    if (arr->size < MAX) {
        arr->data[arr->size++] = value;
    }
}

void shuffle(DynamicArray *arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray arr;
    init(&arr);
    for (int i = 0; i < 10; i++) {
        insert(&arr, i);
    }
    shuffle(&arr);
    printArray(&arr);
    return 0;
}