#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int element) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = element;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void shuffleArray(Array *arr) {
    srand(time(0));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    Array arr;
    initArray(&arr);
    for (int i = 0; i < 10; i++) {
        addElement(&arr, i);
    }
    shuffleArray(&arr);
    printArray(&arr);
    return 0;
}