#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* fillArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int bubbleSort(int* array, int size) {
    int swapped, i, j;
    for (i = 0; i < size - 1; i++) {
        swapped = 0;
        for (j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
    return 0;
}

int main() {
    int* array = fillArray(SIZE);
    printf("Original array: ");
    printArray(array, SIZE);
    bubbleSort(array, SIZE);
    printf("Sorted array: ");
    printArray(array, SIZE);
    free(array);
    return 0;
}