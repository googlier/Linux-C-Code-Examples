#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int *generateRandomArray(int size) {
    int *array = (int *)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX;
    }
    return array;
}

void printArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int *bubbleSort(int *array, int size) {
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
    int size = 10;
    int *array = generateRandomArray(size);
    printf("Original Array: ");
    printArray(array, size);

    array = bubbleSort(array, size);
    printf("Sorted Array: ");
    printArray(array, size);

    free(array);
    return 0;
}