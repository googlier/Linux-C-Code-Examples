#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    int i, min, max;

    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 10000;
    }

    min = arr[0];
    max = arr[0];

    for (i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Min: %d, Max: %d\n", min, max);

    return 0;
}