#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* bubbleSort(int arr[], int n) {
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

int* getRandomArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

int main() {
    int* array = getRandomArray(SIZE);
    printf("Unsorted Array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    int* sortedArray = bubbleSort(array, SIZE);
    printf("Sorted Array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", sortedArray[i]);
    }
    printf("\n");

    free(array);
    return 0;
}