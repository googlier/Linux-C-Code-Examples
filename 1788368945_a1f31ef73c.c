#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initializeArray(Array *arr) {
    arr->count = 0;
}

void addElement(Array *arr, int value) {
    if (arr->count < ARRAY_SIZE) {
        arr->data[arr->count++] = value;
    }
}

void shuffleArray(Array *arr) {
    srand(time(NULL));
    for (int i = arr->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initializeArray(&arr);
    for (int i = 0; i < 20; i++) {
        addElement(&arr, i);
    }
    shuffleArray(&arr);
    printArray(&arr);
    return 0;
}