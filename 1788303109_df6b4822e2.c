#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int array[SIZE], i, max, min;

    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    max = array[0];
    min = array[0];

    for (i = 1; i < SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
        if (array[i] < min) {
            min = array[i];
        }
    }

    printf("Array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Max: %d\n", max);
    printf("Min: %d\n", min);

    return 0;
}