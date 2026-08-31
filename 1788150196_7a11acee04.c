#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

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
        int minIdx = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        int temp = arr[minIdx];
        arr[minIdx] = arr[i];
        arr[i] = temp;
    }
}

void (*strategyExecute(Strategy s, int arr[], int size)) {
    return s.execute;
}

int main() {
    srand(time(0));
    int arr[SIZE], size = 0;
    int choice;

    while (size < SIZE) {
        arr[size] = rand() % 100;
        size++;
    }

    printf("Array generated:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    Strategy strategy;
    printf("Choose sorting algorithm (1: Bubble Sort, 2: Selection Sort): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            strategy.execute = bubbleSort;
            break;
        case 2:
            strategy.execute = selectionSort;
            break;
        default:
            printf("Invalid choice. Using Bubble Sort by default.\n");
            strategy.execute = bubbleSort;
            break;
    }

    int (*sortFunc)(int[], int) = strategyExecute(strategy, arr, size);
    sortFunc(arr, size);

    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}