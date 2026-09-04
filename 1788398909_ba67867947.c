#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void fillArray(Array *arr, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = min + rand() % (max - min + 1);
    }
}

int findMax(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < SIZE; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    Array arr;
    fillArray(&arr, 1, 100);
    int max = findMax(&arr);
    printf("Max value in array: %d\n", max);
    return 0;
}