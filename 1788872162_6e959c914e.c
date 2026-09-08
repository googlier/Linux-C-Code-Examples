#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void fillArray(int arr[], int size);
void printArray(int arr[], int size);
void swap(int *xp, int *yp);

int main() {
    srand(time(0));
    int arr[SIZE];
    fillArray(arr, SIZE);
    printf("Original array: ");
    printArray(arr, SIZE);
    bubbleSort(arr, SIZE);
    printf("Sorted array: ");
    printArray(arr, SIZE);
    return 0;
}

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

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(int arr[], int size) {
    for(int i = 0; i < size-1; i++) {
        for(int j = 0; j < size-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}