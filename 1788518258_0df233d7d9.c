#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int arr[SIZE];
    int i, j, temp;

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Shuffle array using Fisher-Yates shuffle algorithm
    for (i = SIZE - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    printf("Shuffled array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}