#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < MAX) {
        arr->data[arr->size++] = value;
    }
}

void bubbleSort(Array *arr) {
    int i, j, temp;
    for (i = 0; i < arr->size - 1; i++) {
        for (j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

void printArray(Array *arr) {
    int i;
    for (i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < 10; i++) {
        addElement(&arr, rand() % 100);
    }

    bubbleSort(&arr);
    printArray(&arr);

    return 0;
}