#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void shuffle(int *array, size_t n) {
    srand(time(NULL));
    for (size_t i = 0; i < n - 1; ++i) {
        size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
        int t = array[j];
        array[j] = array[i];
        array[i] = t;
    }
}

int* selection_sort(int *array, size_t n) {
    for (size_t i = 0; i < n - 1; ++i) {
        size_t min_index = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (array[j] < array[min_index]) {
                min_index = j;
            }
        }
        int t = array[min_index];
        array[min_index] = array[i];
        array[i] = t;
    }
    return array;
}

int main() {
    int array[ARRAY_SIZE];
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        array[i] = i + 1;
    }
    shuffle(array, ARRAY_SIZE);
    selection_sort(array, ARRAY_SIZE);
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        printf("%d ", array[i]);
    }
    printf("\n");
    return 0;
}