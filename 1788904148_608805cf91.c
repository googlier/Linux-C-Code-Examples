#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* mallocSafe(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void bubbleSort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int* generateRandomArray(int size) {
    int* arr = (int*)mallocSafe(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

int main() {
    int* array = generateRandomArray(SIZE);
    bubbleSort(array, SIZE);
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    free(array);
    return 0;
}