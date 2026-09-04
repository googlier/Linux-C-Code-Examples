#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    int array[ARRAY_SIZE];
    srand(time(NULL));

    // Fill array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Find the maximum value in the array
    int max_value = array[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
        }
    }

    printf("Maximum value in the array: %d\n", max_value);

    return 0;
}