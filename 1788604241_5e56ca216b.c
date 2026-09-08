#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    int array[n];
    int i, j, temp;

    // Fill array with random numbers
    for (i = 0; i < n; i++) {
        array[i] = rand() % 100;
    }

    // Bubble sort
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    // Print sorted array
    for (i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}