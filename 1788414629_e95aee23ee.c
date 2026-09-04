#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->data = (int *)malloc(SIZE * sizeof(int));
    arr->size = SIZE;
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void shuffleArray(Array *arr) {
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initializeArray(&arr);
    printf("Original Array: ");
    printArray(&arr);
    shuffleArray(&arr);
    printf("Shuffled Array: ");
    printArray(&arr);
    free(arr.data);
    return 0;
}