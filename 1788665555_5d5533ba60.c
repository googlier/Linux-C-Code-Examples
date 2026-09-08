#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void shuffle(int *array, size_t n) {
    if (n > 1) {
        size_t i;
        for (i = n - 1; i > 0; i--) {
            size_t j = (size_t) rand() / (RAND_MAX / (i + 1));
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i + 1;
    }

    shuffle(array, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}