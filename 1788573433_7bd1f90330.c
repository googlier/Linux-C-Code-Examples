#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int length;
    int initialized;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (!instance.initialized) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        instance.length = SIZE;
        instance.initialized = 1;
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int*, int);
} Strategy;

void bubbleSort(int *arr, int n) {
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

void insertionSort(int *arr, int n) {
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

void setStrategy(Strategy *strategy, void (*func)(int*, int)) {
    strategy->execute = func;
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    Strategy strategy;
    setStrategy(&strategy, bubbleSort);

    strategy.execute(singleton->data, singleton->length);

    for (int i = 0; i < singleton->length; i++) {
        printf("%d ", singleton->data[i]);
    }

    free(singleton->data);
    return 0;
}