#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Strategy Pattern Interface
typedef struct Strategy {
    void (*execute)(int arr[], int size);
} Strategy;

// Concrete Strategy: Bubble Sort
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

// Concrete Strategy: Quick Sort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + rand() % (high - low);
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;
        int pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < pivot) {
                i++;
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int piFinal = i + 1;
        quickSort(arr, low, piFinal - 1);
        quickSort(arr, piFinal + 1, high);
    }
}

// Context
void context(Strategy* strategy, int arr[], int size) {
    strategy->execute(arr, size);
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
    printf("Original array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 2;
    if (choice == 0) {
        strategy->execute = bubbleSort;
    } else {
        strategy->execute = quickSort;
    }

    context(strategy, arr, ARRAY_SIZE);

    printf("Sorted array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(strategy);
    return 0;
}