#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.size == 0) {
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*sort)(int*, int);
} Strategy;

void bubbleSort(int* arr, int n) {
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

void insertionSort(int* arr, int n) {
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

void setStrategy(Strategy* strategy, int choice) {
    if (choice == 1) {
        strategy->sort = bubbleSort;
    } else {
        strategy->sort = insertionSort;
    }
}

int main() {
    Singleton* instance = getInstance();
    Strategy strategy;
    setStrategy(&strategy, 1); // 1 for Bubble Sort, 2 for Insertion Sort

    strategy.sort(instance->data, instance->size);

    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }

    return 0;
}