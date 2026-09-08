#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    int *array = (int *)malloc(size * sizeof(int));
    int i;

    for (i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    printf("Original array:\n");
    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    int *sorted_array = (int *)malloc(size * sizeof(int));
    for (i = 0; i < size; i++) {
        sorted_array[i] = array[i];
    }

    // Bubble sort
    for (i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (sorted_array[j] > sorted_array[j + 1]) {
                int temp = sorted_array[j];
                sorted_array[j] = sorted_array[j + 1];
                sorted_array[j + 1] = temp;
            }
        }
    }

    printf("Sorted array:\n");
    for (i = 0; i < size; i++) {
        printf("%d ", sorted_array[i]);
    }
    printf("\n");

    free(array);
    free(sorted_array);

    return 0;
}