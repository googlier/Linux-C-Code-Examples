#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int* generateRandomArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        array[i] = rand() % MAX_NUM;
    }
    return array;
}

void printArray(int* array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void quickSort(int* array, int low, int high) {
    if (low < high) {
        int pivot = array[high];
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (array[j] < pivot) {
                i++;
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
        int temp = array[i + 1];
        array[i + 1] = array[high];
        array[high] = temp;
        int pi = i + 1;

        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    int size = 10;
    int* array = generateRandomArray(size);

    printf("Original Array:\n");
    printArray(array, size);

    quickSort(array, 0, size - 1);

    printf("Sorted Array:\n");
    printArray(array, size);

    free(array);
    return 0;
}