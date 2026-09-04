#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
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
    Array arr;
    initArray(&arr);
    int max = findMax(&arr);
    printf("The maximum element in the array is: %d\n", max);
    return 0;
}