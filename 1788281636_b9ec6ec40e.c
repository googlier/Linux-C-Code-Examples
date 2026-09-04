#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int array[SIZE];
    int temp, randomIndex;

    // Fill array with random numbers
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Shuffle array using Fisher-Yates shuffle algorithm
    for (int i = SIZE - 1; i > 0; i--) {
        randomIndex = rand() % (i + 1);
        temp = array[i];
        array[i] = array[randomIndex];
        array[randomIndex] = temp;
    }

    // Print shuffled array
    printf("Shuffled array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}