#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < MAX) {
        arr->data[arr->size++] = value;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    Array arr;
    initializeArray(&arr);

    for (int i = 0; i < 10; i++) {
        addElement(&arr, rand() % 100);
    }

    printArray(&arr);

    return 0;
}