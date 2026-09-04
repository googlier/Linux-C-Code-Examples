#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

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
    srand(time(NULL));
    int arr[SIZE];
    int i;

    for (i = 0; i < SIZE; i++)
        arr[i] = rand() % 100;

    printf("Original array: \n");
    printArray(arr, SIZE);

    insertionSort(arr, SIZE);

    printf("\nSorted array: \n");
    printArray(arr, SIZE);

    return 0;
}