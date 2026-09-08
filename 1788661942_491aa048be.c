#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Interface
typedef void (*Strategy)(int*, int);

// Bubble Sort Strategy
void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Quick Sort Strategy
void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j <= high- 1; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i+1];
        arr[i+1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Context
void sortArray(int* arr, int n, Strategy strategy) {
    strategy(arr, n);
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for(int i=0;i<SIZE;i++){
        arr[i]=rand()%100;
    }

    printf("Unsorted array:\n");
    for(int i=0;i<SIZE;i++){
        printf("%d ", arr[i]);
    }
    printf("\n");

    Strategy strategy = (rand() % 2 == 0) ? bubbleSort : quickSort;
    sortArray(arr, SIZE, strategy);

    printf("Sorted array:\n");
    for(int i=0;i<SIZE;i++){
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}