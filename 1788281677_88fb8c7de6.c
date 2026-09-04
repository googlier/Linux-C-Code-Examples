#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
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
    int max = findMax(&arr);
    printf("Max value: %d\n", max);
    return 0;
}