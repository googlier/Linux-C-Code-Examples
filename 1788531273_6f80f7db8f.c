#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Strategy pattern for sorting
typedef void (*SortStrategy)(int arr[], int size);

// Bubble Sort strategy
void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Selection Sort strategy
void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

// Context to use different sorting strategies
typedef struct {
    SortStrategy sortStrategy;
} Context;

// Set the sorting strategy
void setStrategy(Context *context, SortStrategy strategy) {
    context->sortStrategy = strategy;
}

// Execute the current sorting strategy
void executeStrategy(Context *context, int arr[], int size) {
    if (context->sortStrategy != NULL) {
        context->sortStrategy(arr, size);
    }
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    Context context;

    // Initialize array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Randomly choose a sorting strategy
    if (rand() % 2 == 0) {
        setStrategy(&context, bubbleSort);
    } else {
        setStrategy(&context, selectionSort);
    }

    printf("Original array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Execute the chosen sorting strategy
    executeStrategy(&context, arr, ARRAY_SIZE);

    printf("Sorted array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}