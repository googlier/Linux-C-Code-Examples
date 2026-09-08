#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    int max, min;

    // Initialize array with random values
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Find max and min values using a single loop
    max = array[0];
    min = array[0];
    for(int i = 1; i < ARRAY_SIZE; i++) {
        if(array[i] > max) {
            max = array[i];
        }
        if(array[i] < min) {
            min = array[i];
        }
    }

    printf("Array: ");
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    printf("Max: %d, Min: %d\n", max, min);

    return 0;
}