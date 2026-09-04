#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void fillArrayWithRandomNumbers(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 1000;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int findMax(const Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));

    Array arr;
    arr.size = ARRAY_SIZE;

    fillArrayWithRandomNumbers(&arr);
    printf("Random Array:\n");
    printArray(&arr);

    int max = findMax(&arr);
    printf("Maximum element: %d\n", max);

    return 0;
}