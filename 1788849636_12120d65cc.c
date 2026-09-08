#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy interface
typedef struct {
    void (*execute)(int*, int);
} Strategy;

// Concrete strategy 1
void bubbleSort(int* arr, int size) {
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

// Concrete strategy 2
void insertionSort(int* arr, int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Context
void sortArray(int* arr, int size, Strategy* strategy) {
    strategy->execute(arr, size);
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Strategy strategies[] = {
        { bubbleSort },
        { insertionSort }
    };
    int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

    int randomStrategyIndex = rand() % strategyCount;
    Strategy* randomStrategy = &strategies[randomStrategyIndex];

    sortArray(arr, SIZE, randomStrategy);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}