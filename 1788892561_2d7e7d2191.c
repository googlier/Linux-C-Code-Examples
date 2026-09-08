#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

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
    } else {
        printf("Array is full\n");
    }
}

void shuffleArray(Array *arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    Array myArray;
    initializeArray(&myArray);

    for (int i = 0; i < 10; i++) {
        addElement(&myArray, i);
    }

    shuffleArray(&myArray);

    for (int i = 0; i < myArray.size; i++) {
        printf("%d ", myArray.data[i]);
    }

    return 0;
}