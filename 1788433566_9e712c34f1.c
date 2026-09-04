#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void init(DynamicArray *arr) {
    arr->size = 0;
}

void push(DynamicArray *arr, int value) {
    if (arr->size >= MAX_SIZE) {
        printf("Array is full\n");
        return;
    }
    arr->data[arr->size++] = value;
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

int main() {
    DynamicArray arr;
    init(&arr);

    for (int i = 0; i < 10; i++) {
        push(&arr, i + 1);
    }

    shuffle(&arr);

    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }

    return 0;
}