#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = generateRandomNumber(1, 1000);
    }
    printf("Original array: \n");
    printArray(arr, ARRAY_SIZE);
    bubbleSort(arr, ARRAY_SIZE);
    printf("\nSorted array: \n");
    printArray(arr, ARRAY_SIZE);
    return 0;
}