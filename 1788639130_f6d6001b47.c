#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* generateArray(int size) {
    int *arr = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void printArray(int *arr, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void selectionSort(int *arr, int size) {
    for(int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for(int j = i + 1; j < size; j++) {
            if(arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if(minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}

int main() {
    srand(time(0));
    int *arr = generateArray(SIZE);
    printf("Original array: ");
    printArray(arr, SIZE);
    selectionSort(arr, SIZE);
    printf("Sorted array: ");
    printArray(arr, SIZE);
    free(arr);
    return 0;
}