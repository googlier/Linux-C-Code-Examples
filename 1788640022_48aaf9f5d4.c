#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void shuffle(int *array, size_t n) {
    if (n > 1) {
        for (size_t i = n - 1; i > 0; i--) {
            size_t j = (rand() / (RAND_MAX / (i + 1)));
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void print_array(int *array, size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int array[SIZE];
    for (size_t i = 0; i < SIZE; i++) {
        array[i] = i;
    }

    shuffle(array, SIZE);
    print_array(array, SIZE);

    return 0;
}