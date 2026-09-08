#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
    int size;
} Array;

Array* createArray() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = SIZE;
    for(int i = 0; i < SIZE; i++) {
        arr->array[i] = rand() % 100;
    }
    return arr;
}

void shuffleArray(Array* arr) {
    srand(time(NULL));
    for(int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->array[i];
        arr->array[i] = arr->array[j];
        arr->array[j] = temp;
    }
}

void printArray(Array* arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    Array* arr = createArray();
    shuffleArray(arr);
    printArray(arr);
    free(arr);
    return 0;
}