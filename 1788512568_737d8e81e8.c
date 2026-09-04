#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

void bubbleSort(int arr[], int n) {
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

void generateRandomArray(int arr[], int size) {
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

int main() {
    srand(time(0));
    int arr[MAX];
    int size = MAX;

    generateRandomArray(arr, size);
    printf("Original array: ");
    printArray(arr, size);

    bubbleSort(arr, size);
    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}