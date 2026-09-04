#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void shuffle(int *array, size_t n) {
    if (n > 1) {
        for (size_t i = 0; i < n - 1; ++i) {
            size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void display(int *array, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        array[i] = i + 1;
    }
    shuffle(array, ARRAY_SIZE);
    display(array, ARRAY_SIZE);
    return 0;
}