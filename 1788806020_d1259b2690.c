#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    int i;

    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int max_value = array[0];
    int min_value = array[0];

    for (i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
        }
        if (array[i] < min_value) {
            min_value = array[i];
        }
    }

    printf("Max value: %d\n", max_value);
    printf("Min value: %d\n", min_value);

    return 0;
}