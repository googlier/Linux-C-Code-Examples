#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* fillArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    srand(time(NULL));
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void printArray(int* arr, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int* arr, int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main() {
    int* arr = fillArray(SIZE);
    printf("Original array: ");
    printArray(arr, SIZE);
    bubbleSort(arr, SIZE);
    printf("Sorted array: ");
    printArray(arr, SIZE);
    free(arr);
    return 0;
}