#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* randomArray(int size, int range) {
    int* arr = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % range;
    }
    return arr;
}

void bubbleSort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    int range = 100;
    int* arr = randomArray(size, range);
    printf("Original array: \n");
    printArray(arr, size);
    bubbleSort(arr, size);
    printf("Sorted array: \n");
    printArray(arr, size);
    free(arr);
    return 0;
}