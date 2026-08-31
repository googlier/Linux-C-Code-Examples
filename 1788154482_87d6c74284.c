#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    int i, temp;

    // Initialize array with random values
    for(i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Shuffle array using Fisher-Yates algorithm
    for(i = ARRAY_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // Print shuffled array
    printf("Shuffled array: ");
    for(i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}