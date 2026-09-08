#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int* generateRandomArray(int size) {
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

void selectionSort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[minIndex]) {
                minIndex = j;
            }
        }
        int temp = array[minIndex];
        array[minIndex] = array[i];
        array[i] = temp;
    }
}

int main() {
    int size = SIZE;
    int* array = generateRandomArray(size);
    printf("Original array: \n");
    printArray(array, size);
    selectionSort(array, size);
    printf("Sorted array: \n");
    printArray(array, size);
    free(array);
    return 0;
}