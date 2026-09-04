#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];

    // Initialize array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }

    // Sort the array using QuickSort
    int left = 0, right = ARRAY_SIZE - 1;
    while (left < right) {
        int pivot = array[left];
        int i = left, j = right;
        while (i < j) {
            do { j--; } while (array[j] > pivot);
            do { i++; } while (array[i] < pivot);
            if (i < j) {
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
        array[left] = array[j];
        array[j] = pivot;
        if (j <= (left + right) / 2)
            left = j + 1;
        else
            right = j - 1;
    }

    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}