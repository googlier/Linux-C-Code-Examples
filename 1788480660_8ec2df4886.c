#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int main() {
    srand(time(NULL));
    int array[SIZE];
    int i, j, temp;
    int *minPtr;

    // Initialize array with random numbers
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Bubble sort using pointer to minimum element
    for (i = 0; i < SIZE - 1; i++) {
        minPtr = &array[i];
        for (j = i + 1; j < SIZE; j++) {
            if (*minPtr > array[j]) {
                minPtr = &array[j];
            }
        }
        temp = *minPtr;
        *minPtr = array[i];
        array[i] = temp;
    }

    // Print sorted array
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}