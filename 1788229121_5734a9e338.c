#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    int sum = 0;

    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
        sum += arr[i];
    }

    printf("Random array: ");
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Sum of array elements: %d\n", sum);

    return 0;
}