#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generateRandomNumber() {
    return rand() % MAX;
}

void* allocateMemory(size_t size) {
    return malloc(size);
}

void freeMemory(void* ptr) {
    free(ptr);
}

void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void printArray(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int n = generateRandomNumber() + 1;
    int* arr = (int*)allocateMemory(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber();
    }

    printf("Original array: ");
    printArray(arr, n);

    bubbleSort(arr, n);

    printf("Sorted array: ");
    printArray(arr, n);

    freeMemory(arr);

    return 0;
}