#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* createArray(int size) {
    return malloc(size * sizeof(int));
}

void initializeArray(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bubbleSort(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void printArray(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int* array = createArray(ARRAY_SIZE);
    initializeArray(array, ARRAY_SIZE);
    printf("Original array: ");
    printArray(array, ARRAY_SIZE);
    bubbleSort(array, ARRAY_SIZE);
    printf("Sorted array: ");
    printArray(array, ARRAY_SIZE);
    free(array);
    return 0;
}