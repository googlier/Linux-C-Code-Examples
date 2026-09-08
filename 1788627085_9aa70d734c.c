#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    for (int i = 0; i < SIZE / 2; i++) {
        int temp = array[i];
        array[i] = array[SIZE - i - 1];
        array[SIZE - i - 1] = temp;
    }

    printf("Reversed array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}