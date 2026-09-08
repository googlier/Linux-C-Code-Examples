#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int* createRandomArray(int size) {
    int *array = (int*)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void bubbleSort(int *array, int size) {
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

int main() {
    int *array = createRandomArray(ARRAY_SIZE);
    printf("Original array:\n");
    printArray(array, ARRAY_SIZE);

    bubbleSort(array, ARRAY_SIZE);

    printf("Sorted array:\n");
    printArray(array, ARRAY_SIZE);

    free(array);
    return 0;
}