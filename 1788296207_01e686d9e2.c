#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    int max = 0;
    int *max_ptr = &max;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
        if (array[i] > *max_ptr) {
            *max_ptr = array[i];
        }
    }

    printf("Maximum value in the array: %d\n", *max_ptr);

    return 0;
}