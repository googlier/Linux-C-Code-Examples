#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];
    int i, sum = 0;

    // Fill array with random numbers
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Calculate sum of array
    for (i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }

    // Print array and sum
    printf("Array: ");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\nSum: %d\n", sum);

    return 0;
}