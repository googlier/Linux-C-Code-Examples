#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int data[MAX_LEN];
    int size;
} Array;

void initArray(Array *arr, int *values, int length) {
    arr->size = length;
    memcpy(arr->data, values, length * sizeof(int));
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void shuffleArray(Array *arr) {
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    srand(time(NULL));

    int values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    Array arr;
    initArray(&arr, values, 10);

    printf("Original array: ");
    printArray(&arr);

    shuffleArray(&arr);

    printf("Shuffled array: ");
    printArray(&arr);

    return 0;
}