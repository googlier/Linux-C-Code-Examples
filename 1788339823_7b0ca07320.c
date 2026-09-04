#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

// Strategy interface
typedef void (*Strategy)(int arr[], int size);

// Bubble Sort strategy
void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size-1; i++) {
        for (int j = 0; j < size-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Quick Sort strategy
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + (high - low) / 2;
        int pivot = arr[pi];
        int i = low - 1, j = high + 1;
        while (1) {
            do i++; while (arr[i] < pivot);
            do j--; while (arr[j] > pivot);
            if (i >= j) break;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
        quickSort(arr, low, j);
        quickSort(arr, j + 1, high);
    }
}

// Context struct
typedef struct {
    Strategy strategy;
} Context;

// Set strategy in context
void setStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

// Execute strategy
void executeStrategy(Context *context, int arr[], int size) {
    context->strategy(arr, size);
}

int main() {
    srand(time(0));
    int size = rand() % (MAX - 1) + 2;
    int arr[size];
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    Context context;
    if (rand() % 2 == 0) {
        setStrategy(&context, bubbleSort);
    } else {
        setStrategy(&context, quickSort);
    }
    executeStrategy(&context, arr, size);
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}