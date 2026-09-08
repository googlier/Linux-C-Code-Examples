#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy pattern
typedef struct {
    int (*sort)(int arr[], int n);
} SortingStrategy;

int bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
    return 0;
}

int insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i-1;
        while (j >=0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j = j-1;
        }
        arr[j+1] = key;
    }
    return 0;
}

SortingStrategy sortingStrategy[2] = { {bubbleSort}, {insertionSort} };

// Context
typedef struct {
    SortingStrategy strategy;
} SortContext;

void setSortingStrategy(SortContext *context, SortingStrategy strategy) {
    context->strategy = strategy;
}

int sortArray(SortContext *context, int arr[], int n) {
    return context->strategy.sort(arr, n);
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    SortContext context;
    int choice = rand() % 2;
    setSortingStrategy(&context, sortingStrategy[choice]);

    printf("Original array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sortArray(&context, arr, SIZE);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}