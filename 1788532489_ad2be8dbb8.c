#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addToArray(Array *arr, int value) {
    if (arr->size < MAX_NUM) {
        arr->data[arr->size++] = value;
    } else {
        printf("Array is full!\n");
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initArray(&arr);

    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addToArray(&arr, rand() % MAX_NUM);
    }

    printArray(&arr);

    return 0;
}