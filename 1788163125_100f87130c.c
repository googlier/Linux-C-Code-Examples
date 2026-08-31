#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int array[SIZE], i, max;

    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    max = array[0];
    for (i = 1; i < SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("The maximum value in the array is: %d\n", max);

    return 0;
}