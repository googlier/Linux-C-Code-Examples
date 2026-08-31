```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int getRandomNumber(int range) {
    return rand() % range;
}

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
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
    srand(time(NULL));
    int arr[MAX], n = getRandomNumber(MAX);
    for (int i = 0; i < n; i++) {
        arr[i] = getRandomNumber(MAX);
    }
    printf("Original array:\n");
    printArray(arr, n);
    bubbleSort(arr, n);
    printf("Sorted array:\n");
    printArray(arr, n);
    return 0;
}
```