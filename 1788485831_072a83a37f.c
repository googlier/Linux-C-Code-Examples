#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initArray(Array *array) {
    array->count = 0;
}

void addToArray(Array *array, int value) {
    if (array->count < ARRAY_SIZE) {
        array->data[array->count++] = value;
    }
}

int findMax(Array *array) {
    if (array->count == 0) {
        return -1;
    }
    int max = array->data[0];
    for (int i = 1; i < array->count; i++) {
        if (array->data[i] > max) {
            max = array->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Array array;
    initArray(&array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int value = rand() % 100;
        addToArray(&array, value);
    }

    int max = findMax(&array);
    printf("Max value in array: %d\n", max);

    return 0;
}