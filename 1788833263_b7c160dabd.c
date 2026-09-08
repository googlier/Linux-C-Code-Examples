#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void fillArray(int arr[], int size) {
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

void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

int main() {
    srand(time(0));
    int size = 10;
    int arr[size];

    fillArray(arr, size);
    printf("Original array: ");
    printArray(arr, size);

    selectionSort(arr, size);
    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}