#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int array[SIZE];
    int i, j, temp;

    // Fill array with random numbers
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Bubble sort implementation
    for (i = 0; i < SIZE - 1; i++) {
        for (j = 0; j < SIZE - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    // Print sorted array
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}