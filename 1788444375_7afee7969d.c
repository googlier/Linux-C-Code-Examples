#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    int i, min, max;

    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    min = max = array[0];

    for (i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] < min) {
            min = array[i];
        }
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("Min: %d\n", min);
    printf("Max: %d\n", max);

    return 0;
}