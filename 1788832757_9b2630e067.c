#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void generateRandomArray(int arr[], int size);
void bubbleSort(int arr[], int size);
void printArray(int arr[], int size);

int main() {
    srand(time(0));
    int arr[SIZE];
    generateRandomArray(arr, SIZE);
    printf("Original array: \n");
    printArray(arr, SIZE);
    bubbleSort(arr, SIZE);
    printf("Sorted array: \n");
    printArray(arr, SIZE);
    return 0;
}

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void bubbleSort(int arr[], int size) {
    int temp;
    for (int i = 0; i < size-1; i++) {
        for (int j = 0; j < size-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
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