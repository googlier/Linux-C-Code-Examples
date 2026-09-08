#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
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

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initializeArray(&arr);
    addElement(&arr, 1);
    addElement(&arr, 2);
    addElement(&arr, 3);
    addElement(&arr, 4);
    addElement(&arr, 5);

    printf("Original array: ");
    printArray(&arr);

    shuffleArray(&arr);

    printf("Shuffled array: ");
    printArray(&arr);

    return 0;
}