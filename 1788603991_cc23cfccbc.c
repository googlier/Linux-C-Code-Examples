#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int arr[SIZE], i, j, temp, key;

    // Generate random array
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Selection sort
    for (i = 0; i < SIZE - 1; i++) {
        key = i;
        for (j = i + 1; j < SIZE; j++) {
            if (arr[j] < arr[key]) {
                key = j;
            }
        }
        temp = arr[i];
        arr[i] = arr[key];
        arr[key] = temp;
    }

    // Print sorted array
    printf("Sorted array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}