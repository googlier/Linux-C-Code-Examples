#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int array[SIZE], i, j, temp;
    for (i = 0; i < SIZE; i++) array[i] = rand() % 100;

    printf("Original array: ");
    for (i = 0; i < SIZE; i++) printf("%d ", array[i]);

    for (i = 0; i < SIZE - 1; i++) {
        for (j = i + 1; j < SIZE; j++) {
            if (array[i] > array[j]) {
                temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }

    printf("\nSorted array: ");
    for (i = 0; i < SIZE; i++) printf("%d ", array[i]);

    return 0;
}