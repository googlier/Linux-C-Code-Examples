#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int array[SIZE];
    int i;

    // Generate random numbers and store in array
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Print original array
    printf("Original array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Shuffle array using Fisher-Yates (Knuth) shuffle
    for (i = SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }

    // Print shuffled array
    printf("Shuffled array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}