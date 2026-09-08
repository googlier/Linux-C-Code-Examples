#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void fillArrayWithRandomValues(Array *arr) {
    srand(time(0));
    for (int i = 0; i < arr->length; i++) {
        arr->data[i] = rand() % 100;
    }
}

int findMaxValue(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->length; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    Array arr;
    arr.length = ARRAY_SIZE;
    fillArrayWithRandomValues(&arr);
    int max = findMaxValue(&arr);
    printf("Max value in array: %d\n", max);
    return 0;
}