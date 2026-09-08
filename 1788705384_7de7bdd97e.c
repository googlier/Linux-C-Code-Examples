#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int arr[], int n);
} Strategy;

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

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + rand() % (high - low + 1);
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        int pivot = arr[high];
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        temp = arr[i+1];
        arr[i+1] = arr[high];
        arr[high] = temp;

        pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void strategyExecute(Strategy *strategy, int arr[], int n) {
    strategy->execute(arr, n);
}

int main() {
    srand(time(NULL));

    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Strategy strategies[] = {
        { bubbleSort },
        { quickSort }
    };

    int strategyIndex = rand() % 2;

    printf("Original array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    strategyExecute(&strategies[strategyIndex], arr, SIZE);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}