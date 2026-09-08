#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void generateRandomArray(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE];
    generateRandomArray(arr, SIZE);
    printf("Original array: \n");
    printArray(arr, SIZE);

    bubbleSort(arr, SIZE);
    printf("\nSorted array using Bubble Sort: \n");
    printArray(arr, SIZE);

    int arr2[SIZE];
    generateRandomArray(arr2, SIZE);
    printf("\nOriginal array: \n");
    printArray(arr2, SIZE);

    quickSort(arr2, 0, SIZE - 1);
    printf("\nSorted array using Quick Sort: \n");
    printArray(arr2, SIZE);

    return 0;
}