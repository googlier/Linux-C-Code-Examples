#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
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

int main() {
    srand(time(NULL));
    int n = generateRandomNumber(1, 20);
    int arr[n];

    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber(1, MAX_VALUE);
        printf("%d ", arr[i]);
    }
    printf("\n");

    bubbleSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}