#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    int data[MAX_LENGTH];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < MAX_LENGTH) {
        arr->data[arr->size++] = value;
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
    initArray(&myArray);
    addElement(&myArray, 1);
    addElement(&myArray, 2);
    addElement(&myArray, 3);
    addElement(&myArray, 4);
    addElement(&myArray, 5);

    shuffleArray(&myArray);

    for (int i = 0; i < myArray.size; i++) {
        printf("%d ", myArray.data[i]);
    }

    return 0;
}