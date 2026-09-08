#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int* generateRandomArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
    return arr;
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void insertionSort(int* arr, int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    int* arr = generateRandomArray(size);
    printf("Original array: ");
    printArray(arr, size);
    insertionSort(arr, size);
    printf("Sorted array: ");
    printArray(arr, size);
    free(arr);
    return 0;
}