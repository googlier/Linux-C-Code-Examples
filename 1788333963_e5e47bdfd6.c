#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* bubbleSort(int* arr, int n) {
    int i, j, temp;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
    return arr;
}

void printArray(int* arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int* arr = (int*)malloc(SIZE * sizeof(int));
    int i;

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    printArray(arr, SIZE);

    int* sortedArr = bubbleSort(arr, SIZE);

    printf("Sorted array: ");
    printArray(sortedArr, SIZE);

    free(arr);
    free(sortedArr);

    return 0;
}