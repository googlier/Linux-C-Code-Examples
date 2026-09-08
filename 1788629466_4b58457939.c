#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    srand(time(0));
    int numbers[ARRAY_SIZE];
    int sum = 0;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        numbers[i] = rand() % 100;
        sum += numbers[i];
    }

    printf("Sum of random numbers: %d\n", sum);

    return 0;
}