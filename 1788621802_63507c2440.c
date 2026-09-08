#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void generateRandomArray(int *array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

int main() {
    int array[SIZE];
    generateRandomArray(array, SIZE);
    printf("Original array: ");
    printArray(array, SIZE);
    bubbleSort(array, SIZE);
    printf("Sorted array: ");
    printArray(array, SIZE);
    return 0;
}