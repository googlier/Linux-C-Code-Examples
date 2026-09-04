#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    int i, sum = 0;

    for(i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
        sum += array[i];
    }

    int average = sum / ARRAY_SIZE;
    printf("Average of array elements: %d\n", average);

    return 0;
}