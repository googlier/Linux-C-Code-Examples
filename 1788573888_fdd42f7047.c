#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 1000;
    }
}

void selectionSort(int *data, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (data[j] < data[min_index]) {
                min_index = j;
            }
        }
        int temp = data[min_index];
        data[min_index] = data[i];
        data[i] = temp;
    }
}

void printArray(int *data, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initializeArray(&arr);
    selectionSort(arr.data, arr.size);
    printArray(arr.data, arr.size);
    free(arr.data);
    return 0;
}