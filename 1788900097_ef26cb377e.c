#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void generateRandomArray(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void insertionSort(int arr[], int size) {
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
    int size = 10;
    int arr[MAX];

    generateRandomArray(arr, size);
    printf("Original array: \n");
    printArray(arr, size);

    insertionSort(arr, size);
    printf("Sorted array: \n");
    printArray(arr, size);

    return 0;
}