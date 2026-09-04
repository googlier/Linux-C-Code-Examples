#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void shuffle(int *array, size_t n) {
    if (n > 1) {
        srand(time(NULL));
        for (size_t i = n - 1; i > 0; i--) {
            size_t j = (rand() % (i + 1));
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void printArray(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i + 1;
    }

    shuffle(array, ARRAY_SIZE);
    printArray(array, ARRAY_SIZE);

    return 0;
}