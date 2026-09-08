#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

// Concrete Strategy: Bubble Sort
void bubbleSort(int* arr) {
    int n = MAX_SIZE;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Concrete Strategy: Quick Sort
void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Context
void context(Strategy* strategy, int* arr) {
    strategy->execute(arr);
}

int main() {
    srand(time(NULL));
    int arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original Array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    Strategy* strategy;
    if (rand() % 2 == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = bubbleSort;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = quickSort;
    }

    context(strategy, arr);

    printf("Sorted Array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(strategy);

    return 0;
}