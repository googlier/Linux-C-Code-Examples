#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int* generateRandomArray(int size) {
    int *array = (int*) malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }
    return array;
}

void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int* bubbleSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    return array;
}

int main() {
    srand(time(0));
    int *array = generateRandomArray(ARRAY_SIZE);
    printf("Original Array: \n");
    printArray(array, ARRAY_SIZE);
    int *sortedArray = bubbleSort(array, ARRAY_SIZE);
    printf("Sorted Array: \n");
    printArray(sortedArray, ARRAY_SIZE);
    free(sortedArray);
    return 0;
}