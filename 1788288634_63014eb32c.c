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

void insert(Array *arr, int value) {
    if (arr->size < MAX_SIZE) {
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
    Array arr;
    initArray(&arr);
    for (int i = 0; i < 10; i++) {
        insert(&arr, rand() % 100);
    }
    int max = findMax(&arr);
    printf("Max value in array: %d\n", max);
    return 0;
}