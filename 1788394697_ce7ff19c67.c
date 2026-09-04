#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void fillArray(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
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
    srand(time(0));
    Array arr;
    fillArray(&arr);
    int max = findMax(&arr);
    printf("Max value: %d\n", max);
    return 0;
}