#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int* generateRandomArray(int size) {
    int *arr = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
    return arr;
}

void printArray(int *arr, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void quickSort(int *arr, int low, int high) {
    if(low < high) {
        int pivot = arr[high];
        int i = (low - 1);
        for(int j = low; j <= high - 1; j++) {
            if(arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    int size = 10;
    int *arr = generateRandomArray(size);
    printf("Original Array: ");
    printArray(arr, size);
    quickSort(arr, 0, size - 1);
    printf("Sorted Array: ");
    printArray(arr, size);
    free(arr);
    return 0;
}