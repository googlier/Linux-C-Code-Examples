#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    int arr[n];
    int i, j, key, pos;

    // Fill array with random numbers
    for (i = 0; i < n; i++) {
        arr[i] = rand() % MAX + 1;
    }

    // Print original array
    printf("Original array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Insertion sort
    for (i = 1; i < n; i++) {
        key = arr[i];
        pos = i - 1;
        while (pos >= 0 && arr[pos] > key) {
            arr[pos + 1] = arr[pos];
            pos--;
        }
        arr[pos + 1] = key;
    }

    // Print sorted array
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}