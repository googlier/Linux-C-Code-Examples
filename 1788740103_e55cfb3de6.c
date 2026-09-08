#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 5;
    int arr[n];
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100;

    printf("Original array: \n");
    printArray(arr, n);

    insertionSort(arr, n);

    printf("\nSorted array: \n");
    printArray(arr, n);

    return 0;
}