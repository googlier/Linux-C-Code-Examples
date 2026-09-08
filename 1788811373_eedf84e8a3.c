#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    arr->data = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(const Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void shuffleArray(Array *arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    Array arr;
    initializeArray(&arr, MAX_SIZE);
    printf("Original Array: ");
    printArray(&arr);
    shuffleArray(&arr);
    printf("Shuffled Array: ");
    printArray(&arr);
    free(arr.data);
    return 0;
}