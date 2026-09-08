#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void shuffle(int *array, size_t n) {
    if (n > 1) {
        size_t i;
        for (i = 0; i < n - 1; i++) {
            size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void insertionSort(int *array, size_t n) {
    for (size_t i = 1; i < n; i++) {
        int key = array[i];
        size_t j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    int array[SIZE];
    for (size_t i = 0; i < SIZE; i++) {
        array[i] = i + 1;
    }
    shuffle(array, SIZE);
    insertionSort(array, SIZE);
    for (size_t i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    return 0;
}