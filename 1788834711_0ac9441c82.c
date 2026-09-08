#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} Array;

void initArray(Array *arr) {
    arr->length = 0;
}

void addElement(Array *arr, int value) {
    if (arr->length < SIZE) {
        arr->data[arr->length++] = value;
    } else {
        printf("Array is full\n");
    }
}

int getElement(Array *arr, int index) {
    if (index >= 0 && index < arr->length) {
        return arr->data[index];
    } else {
        printf("Index out of bounds\n");
        return -1;
    }
}

void shuffleArray(Array *arr) {
    srand(time(NULL));
    for (int i = arr->length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    Array arr;
    initArray(&arr);

    for (int i = 0; i < 15; i++) {
        addElement(&arr, i);
    }

    printf("Original array:\n");
    for (int i = 0; i < arr.length; i++) {
        printf("%d ", getElement(&arr, i));
    }
    printf("\n");

    shuffleArray(&arr);

    printf("Shuffled array:\n");
    for (int i = 0; i < arr.length; i++) {
        printf("%d ", getElement(&arr, i));
    }
    printf("\n");

    return 0;
}