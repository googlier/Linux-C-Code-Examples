#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int* generateArray(int size) {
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

int main() {
    srand(time(NULL));
    int size = 10;
    int* arr = generateArray(size);
    printf("Original Array: ");
    printArray(arr, size);
    bubbleSort(arr, size);
    printf("Sorted Array: ");
    printArray(arr, size);
    free(arr);
    return 0;
}