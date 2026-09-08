#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int size;
} Array;

Array* createArray() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = 0;
    return arr;
}

void addElement(Array* arr, int value) {
    if (arr->size < SIZE) {
        arr->data[arr->size++] = value;
    }
}

void shuffleArray(Array* arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array* arr = createArray();
    for (int i = 0; i < 10; i++) {
        addElement(arr, i);
    }
    printf("Original array: ");
    printArray(arr);
    shuffleArray(arr);
    printf("Shuffled array: ");
    printArray(arr);
    free(arr);
    return 0;
}