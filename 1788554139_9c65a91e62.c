#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* generateArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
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

int main() {
    srand(time(0));
    int* arr = generateArray(SIZE);
    printf("Original array:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    bubbleSort(arr, SIZE);
    printf("\nSorted array:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    free(arr);
    return 0;
}