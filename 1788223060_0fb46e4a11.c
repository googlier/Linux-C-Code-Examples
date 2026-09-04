#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int* generateRandomArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX_NUM;
    }
    return array;
}

void bubbleSort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = 10;
    int* array = generateRandomArray(size);
    printf("Original array: ");
    printArray(array, size);
    bubbleSort(array, size);
    printf("Sorted array: ");
    printArray(array, size);
    free(array);
    return 0;
}