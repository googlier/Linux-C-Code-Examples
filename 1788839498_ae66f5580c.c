#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void selectionSort(int arr[], int n) {
    int i, j, min_idx;

    for (i = 0; i < n-1; i++) {
        min_idx = i;
        for (j = i+1; j < n; j++)
          if (arr[j] < arr[min_idx])
            min_idx = j;

        swap(&arr[min_idx], &arr[i]);
    }
}

void printArray(int arr[], int size) {
    int i;
    for (i=0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++)
        arr[i] = rand() % 1000;

    printf("Original array: \n");
    printArray(arr, ARRAY_SIZE);

    selectionSort(arr, ARRAY_SIZE);

    printf("\nSorted array: \n");
    printArray(arr, ARRAY_SIZE);

    return 0;
}