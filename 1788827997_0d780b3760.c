#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void shuffle(int *array, size_t n) {
    srand(time(0));
    for(size_t i = n - 1; i > 0; --i) {
        size_t j = rand() % (i + 1);
        int t = array[j];
        array[j] = array[i];
        array[i] = t;
    }
}

int findMax(int *array, size_t n) {
    int max = array[0];
    for(size_t i = 1; i < n; ++i) {
        if(array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

int main() {
    int array[SIZE];
    for(size_t i = 0; i < SIZE; ++i) {
        array[i] = i + 1;
    }
    shuffle(array, SIZE);
    int max = findMax(array, SIZE);
    printf("Shuffled array: ");
    for(size_t i = 0; i < SIZE; ++i) {
        printf("%d ", array[i]);
    }
    printf("\nMaximum element: %d\n", max);
    return 0;
}