#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int size;
} Array;

Array createArray(int size) {
    Array arr;
    arr.size = size;
    arr.array = (int *)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr.array[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.array[i]);
    }
    printf("\n");
}

void sortArray(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array arr = createArray(SIZE);
    printArray(arr);
    sortArray(&arr);
    printArray(arr);
    free(arr.array);
    return 0;
}