#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int size;
    int *elements;
} Array;

Array* createArray() {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = ARRAY_SIZE;
    arr->elements = (int*)malloc(arr->size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void shuffleArray(Array *arr) {
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->elements[i];
        arr->elements[i] = arr->elements[j];
        arr->elements[j] = temp;
    }
}

int main() {
    Array *arr = createArray();
    printf("Original array: ");
    printArray(arr);
    shuffleArray(arr);
    printf("Shuffled array: ");
    printArray(arr);
    free(arr->elements);
    free(arr);
    return 0;
}