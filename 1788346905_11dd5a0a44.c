#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Strategy
typedef struct {
    void (*execute)(int[], int);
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

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int minIndex = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

void executeStrategy(Strategy* strategy, int arr[], int n) {
    strategy->execute(arr, n);
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Strategy strategies[] = {{bubbleSort}, {selectionSort}};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    for (int i = 0; i < numStrategies; i++) {
        printf("Using %s:\n", i == 0 ? "Bubble Sort" : "Selection Sort");
        executeStrategy(&strategies[i], arr, SIZE);
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", arr[j]);
        }
        printf("\n\n");
    }

    return 0;
}