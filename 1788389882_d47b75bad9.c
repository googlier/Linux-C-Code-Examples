#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];
    int sum = 0;

    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
        sum += array[i];
    }

    printf("Sum of array elements: %d\n", sum);

    return 0;
}