#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void bubbleSort(int arr[], int n);
void printArray(int arr[], int size);

int main() {
    int arr[SIZE];
    srand(time(0));

    for(int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    bubbleSort(arr, SIZE);

    printf("Sorted array: \n");
    printArray(arr, SIZE);

    return 0;
}

void bubbleSort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                // swap arr[j] and arr[j+1]
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}