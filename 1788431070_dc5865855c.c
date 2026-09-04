#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int arr[], int size);
} Strategy;

// Concrete Strategy: Bubble Sort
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

// Concrete Strategy: Quick Sort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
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
void context(Strategy *strategy, int arr[], int size) {
    strategy->execute(arr, size);
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Strategy strategy;
    if (rand() % 2 == 0) {
        strategy.execute = bubbleSort;
    } else {
        strategy.execute = quickSort;
    }

    context(&strategy, arr, SIZE);

    printf("Sorted Array: \n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}