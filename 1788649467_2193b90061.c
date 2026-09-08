#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE], sum = 0, i;

    // Generate random numbers and calculate their sum
    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
        sum += arr[i];
    }

    printf("Random numbers: ");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSum of random numbers: %d\n", sum);

    return 0;
}