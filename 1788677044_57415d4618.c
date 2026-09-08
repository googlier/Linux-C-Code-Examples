#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

void insertionSort(int arr[], int size) {
    for(int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    srand(time(0));
    int arr[SIZE];
    fillArray(arr, SIZE);
    printf("Original array: ");
    printArray(arr, SIZE);
    insertionSort(arr, SIZE);
    printf("Sorted array: ");
    printArray(arr, SIZE);
    return 0;
}