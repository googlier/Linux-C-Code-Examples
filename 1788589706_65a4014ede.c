#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int* bubbleSort(int arr[], int size) {
    for (int i = 0; i < size-1; i++) {
        for (int j = 0; j < size-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    srand(time(0));
    int arr[SIZE];

    for (int i = 0; i < SIZE; i++)
        arr[i] = rand() % 100;

    printf("Original array: \n");
    printArray(arr, SIZE);

    printf("Sorted array: \n");
    printArray(bubbleSort(arr, SIZE), SIZE);

    return 0;
}