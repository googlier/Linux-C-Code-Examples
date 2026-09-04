#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Strategy
typedef struct Strategy {
    void (*execute)(int*, int);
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

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i-1;
        while (j >= 0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j = j-1;
        }
        arr[j+1] = key;
    }
}

void selectSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int minIdx = i;
        for (int j = i+1; j < n; j++)
            if (arr[j] < arr[minIdx])
                minIdx = j;
        int temp = arr[minIdx];
        arr[minIdx] = arr[i];
        arr[i] = temp;
    }
}

void (*sortStrategy(int choice))(int*, int) {
    switch (choice) {
        case 1: return bubbleSort;
        case 2: return insertionSort;
        case 3: return selectSort;
        default: return bubbleSort;
    }
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++)
        arr[i] = rand() % 1000;

    int choice = rand() % 3 + 1;
    Strategy strategy;
    strategy.execute = sortStrategy(choice);

    strategy.execute(arr, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++)
        printf("%d ", arr[i]);

    return 0;
}