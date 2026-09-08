#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int array[SIZE];
    int *max = &array[0];

    for (int i = 1; i < SIZE; i++) {
        array[i] = rand() % 100;
        if (array[i] > *max) {
            max = &array[i];
        }
    }

    printf("Random array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    printf("Max value: %d\n", *max);

    return 0;
}