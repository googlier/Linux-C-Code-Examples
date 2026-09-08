#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    int i, max_index = 0;

    // Initialize array with random numbers
    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 10000;
    }

    // Find the index of the maximum element
    for (i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] > arr[max_index]) {
            max_index = i;
        }
    }

    // Print the result
    printf("The maximum element is %d at index %d\n", arr[max_index], max_index);

    return 0;
}