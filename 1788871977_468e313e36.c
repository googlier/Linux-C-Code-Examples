#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = SIZE;
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

int searchElement(Array *arr, int target) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array arr;
    initializeArray(&arr);
    int target = rand() % 100;
    int index = searchElement(&arr, target);
    printf("Target %d found at index %d\n", target, index);
    return 0;
}