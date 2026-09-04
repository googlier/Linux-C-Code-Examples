#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

void populateArray(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

int findMax(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Array arr;
    populateArray(&arr);
    int max = findMax(&arr);
    printf("Max value: %d\n", max);
    return 0;
}