#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = ARRAY_SIZE;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*sort)(int*, int);
} Strategy;

void bubbleSort(int* arr, int n) {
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

void insertionSort(int* arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void setStrategy(Strategy* strategy, void (*sortFunc)(int*, int)) {
    strategy->sort = sortFunc;
}

// Client Code
int main() {
    srand(time(0));
    Strategy strategy;
    int* arr = getInstance()->data;

    setStrategy(&strategy, bubbleSort);
    strategy.sort(arr, ARRAY_SIZE);

    printf("Sorted array using Bubble Sort: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    setStrategy(&strategy, insertionSort);
    strategy.sort(arr, ARRAY_SIZE);

    printf("Sorted array using Insertion Sort: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}