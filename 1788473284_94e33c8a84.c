#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Strategy pattern
typedef struct {
    void (*execute)(int* array, int size);
} Strategy;

void quicksort(int* array, int size) {
    if (size <= 1) return;
    int pivot = array[size / 2];
    int i = -1, j = size;
    while (1) {
        do i++; while (array[i] < pivot);
        do j--; while (array[j] > pivot);
        if (i >= j) break;
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
    quicksort(array, j + 1);
    quicksort(array + j + 1, size - j - 1);
}

void bubblesort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void run_strategy(Strategy* strategy, int* array, int size) {
    strategy->execute(array, size);
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    Strategy quicksort_strategy = {quicksort};
    Strategy bubblesort_strategy = {bubblesort};

    printf("Original array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    run_strategy(&quicksort_strategy, array, ARRAY_SIZE);
    printf("Array after quicksort:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    run_strategy(&bubblesort_strategy, array, ARRAY_SIZE);
    printf("Array after bubblesort:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}