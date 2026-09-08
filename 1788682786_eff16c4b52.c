#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void shuffleArray(int *array, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void printArray(int *array, size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int array[MAX_SIZE] = {0};
    size_t n = sizeof(array) / sizeof(array[0]);

    // Initialize array with numbers from 1 to n
    for (size_t i = 0; i < n; i++) {
        array[i] = i + 1;
    }

    // Shuffle the array
    shuffleArray(array, n);

    // Print the shuffled array
    printArray(array, n);

    return 0;
}