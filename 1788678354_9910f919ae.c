#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int arr[SIZE];
    int i, j, temp, min_idx;

    // Initialize array with random values
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Apply selection sort
    for (i = 0; i < SIZE - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < SIZE; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }

    // Print sorted array
    printf("Sorted array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}