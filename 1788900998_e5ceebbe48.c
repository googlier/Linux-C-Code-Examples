#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void bubbleSort(int* arr) {
    int i, j;
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        for (j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int* arr) {
    int i, key, j;
    for (i = 1; i < ARRAY_SIZE; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void strategyExecute(Strategy* strategy, int* arr) {
    strategy->execute(arr);
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Strategy strategies[] = { { bubbleSort }, { insertionSort } };
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    for (int i = 0; i < numStrategies; i++) {
        printf("Strategy %d:\n", i + 1);
        strategyExecute(&strategies[i], arr);
        for (int j = 0; j < ARRAY_SIZE; j++) {
            printf("%d ", arr[j]);
        }
        printf("\n");
    }

    return 0;
}