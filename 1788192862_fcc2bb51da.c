#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    int sum = 0;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
        sum += arr[i];
    }

    printf("Sum of array elements: %d\n", sum);

    return 0;
}