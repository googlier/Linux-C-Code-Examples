#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int array[SIZE];

    // Fill array with random numbers
    for(int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Selection sort
    for(int i = 0; i < SIZE-1; i++) {
        int min_idx = i;
        for(int j = i+1; j < SIZE; j++) {
            if(array[j] < array[min_idx]) {
                min_idx = j;
            }
        }
        int temp = array[min_idx];
        array[min_idx] = array[i];
        array[i] = temp;
    }

    // Print sorted array
    printf("Sorted array: ");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}