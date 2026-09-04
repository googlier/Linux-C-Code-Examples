#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int main() {
    srand(time(NULL));
    int arr[SIZE];
    int i, j, temp;

    // Fill array with random numbers
    for(i = 0; i < SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    // Implement Fisher-Yates shuffle algorithm
    for(i = SIZE - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // Print shuffled array
    for(i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}