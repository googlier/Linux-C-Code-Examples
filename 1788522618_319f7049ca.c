#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void shuffle(int array[], size_t n) {
    if (n > 1) {
        size_t i;
        for (i = n - 1; i > 0; i--) {
            size_t j = (size_t)rand() / (RAND_MAX / (i + 1));
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void printArray(int array[], size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int array[ARRAY_SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    printf("Original array:\n");
    printArray(array, ARRAY_SIZE);

    shuffle(array, ARRAY_SIZE);

    printf("Shuffled array:\n");
    printArray(array, ARRAY_SIZE);

    return 0;
}