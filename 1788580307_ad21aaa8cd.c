#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void fillArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int* bubbleSort(int arr[], int size) {
    int* sortedArr = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        sortedArr[i] = arr[i];
    }
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(sortedArr[j] > sortedArr[j + 1]) {
                int temp = sortedArr[j];
                sortedArr[j] = sortedArr[j + 1];
                sortedArr[j + 1] = temp;
            }
        }
    }
    return sortedArr;
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    fillArray(arr, ARRAY_SIZE);
    printf("Original array: ");
    printArray(arr, ARRAY_SIZE);
    int* sortedArr = bubbleSort(arr, ARRAY_SIZE);
    printf("Sorted array: ");
    printArray(sortedArr, ARRAY_SIZE);
    free(sortedArr);
    return 0;
}