#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void shuffle(int *array, size_t n) {
    if (n > 1) {
        for (size_t i = n - 1; i > 0; i--) {
            size_t j = (rand() / (RAND_MAX / (i + 1))) + 1;
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void bubble_sort(int *array, size_t n) {
    for (size_t i = 0; i < n - 1; i++) {
        for (size_t j = 0; j < n - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int array[SIZE];

    for (int i = 0; i < SIZE; i++) {
        array[i] = i + 1;
    }

    shuffle(array, SIZE);

    printf("Shuffled array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    bubble_sort(array, SIZE);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}