#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generateRandomNumber(int range) {
    return rand() % range;
}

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

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int n = generateRandomNumber(MAX);
    int arr[n];

    printf("Generating random array of size %d\n", n);
    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber(100);
    }

    printf("Original array: ");
    printArray(arr, n);

    bubbleSort(arr, n);

    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}