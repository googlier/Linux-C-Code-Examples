#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int[], int);
} Strategy;

// Bubble Sort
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

// Insertion Sort
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i-1;
        while (j >=0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j = j-1;
        }
        arr[j+1] = key;
    }
}

// Strategy Initialization
void bubbleSortStrategy(Strategy *strategy) {
    strategy->execute = bubbleSort;
}

void insertionSortStrategy(Strategy *strategy) {
    strategy->execute = insertionSort;
}

int main() {
    srand(time(NULL));
    int arr[SIZE];
    Strategy strategy;

    // Randomly Generate Array
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Randomly Select Sort Algorithm
    int choice = rand() % 2;
    if (choice == 0) {
        bubbleSortStrategy(&strategy);
    } else {
        insertionSortStrategy(&strategy);
    }

    // Execute Selected Sort Algorithm
    strategy.execute(arr, SIZE);

    // Print Sorted Array
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}