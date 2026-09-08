#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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

int main() {
    srand(time(0));
    int arr[MAX], n, i;

    n = rand() % 50 + 10; // Random number of elements between 10 and 60

    printf("Original array: ");
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100 + 1; // Random number between 1 and 100
        printf("%d ", arr[i]);
    }
    printf("\n");

    insertionSort(arr, n);

    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}