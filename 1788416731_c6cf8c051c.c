#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addToArray(Array *arr, int value) {
    if (arr->size < MAX_NUM) {
        arr->data[arr->size++] = value;
    }
}

int findMax(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));
    Array myArray;
    initArray(&myArray);

    for (int i = 0; i < 10; i++) {
        addToArray(&myArray, rand() % 100);
    }

    int max = findMax(&myArray);
    printf("Max value in array: %d\n", max);

    return 0;
}