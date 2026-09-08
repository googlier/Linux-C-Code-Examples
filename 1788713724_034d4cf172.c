#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int * generateRandomArray(int size) {
    int *array = (int *)malloc(size * sizeof(int));
    srand(time(NULL));
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void printArray(int *array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void selectionSort(int *array, int size) {
    int i, j, min_idx, temp;
    for (i = 0; i < size - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < size; j++) {
            if (array[j] < array[min_idx]) {
                min_idx = j;
            }
        }
        temp = array[min_idx];
        array[min_idx] = array[i];
        array[i] = temp;
    }
}

int main() {
    int *array = generateRandomArray(ARRAY_SIZE);
    printf("Original array: \n");
    printArray(array, ARRAY_SIZE);
    selectionSort(array, ARRAY_SIZE);
    printf("Sorted array: \n");
    printArray(array, ARRAY_SIZE);
    free(array);
    return 0;
}