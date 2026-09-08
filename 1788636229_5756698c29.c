#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* generateArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    srand(time(0));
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
    int* array = generateArray(SIZE);
    printf("Original array: ");
    printArray(array, SIZE);
    selectionSort(array, SIZE);
    printf("Sorted array: ");
    printArray(array, SIZE);
    free(array);
    return 0;
}