#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Design Pattern: Strategy

// Strategy Interface
typedef struct {
    void (*execute)(int arr[], int n);
} Strategy;

// Concrete Strategy: Bubble Sort
void bubbleSort(int arr[], int n) {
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

// Concrete Strategy: Quick Sort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi-1);
        quickSort(arr, pi+1, high);
    }
}

int partition(int arr[], int low, int high) {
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
    return (i + 1);
}

// Context
void context(Strategy *strategy, int arr[], int n) {
    strategy->execute(arr, n);
}

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    int arr[n];

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }

    Strategy *strategy = malloc(sizeof(Strategy));
    int choice = rand() % 2 + 1;

    if (choice == 1) {
        strategy->execute = bubbleSort;
    } else {
        strategy->execute = quickSort;
    }

    context(strategy, arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    free(strategy);
    return 0;
}