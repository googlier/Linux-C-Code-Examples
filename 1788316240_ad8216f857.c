#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    int i, max_value, max_index;

    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }

    max_value = array[0];
    max_index = 0;

    for (i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
            max_index = i;
        }
    }

    printf("The maximum value in the array is: %d at index: %d\n", max_value, max_index);

    return 0;
}