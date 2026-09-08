#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int arr[SIZE], sum = 0;

    // Generate random numbers and calculate sum
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
        sum += arr[i];
    }

    printf("Random numbers: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Sum of numbers: %d\n", sum);

    return 0;
}