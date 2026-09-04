#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = 0;
    instance.size = ARRAY_SIZE;
    return &instance;
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

void addObserver(Observer* observer, void (*callback)(int)) {
    observer->update = callback;
}

void notifyObservers(int value) {
    Singleton* singleton = getInstance();
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    addObserver(observer, [](int value) {
        printf("Observed value: %d\n", value);
    });
    observer->update(value);
    free(observer);
}

// Strategy Design Pattern
typedef struct {
    void (*sort)(int*, int);
} SortStrategy;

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

void setSortStrategy(SortStrategy* strategy, void (*sort)(int*, int)) {
    strategy->sort = sort;
}

void sortArray(int* arr, int n, SortStrategy* strategy) {
    strategy->sort(arr, n);
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    SortStrategy strategy;
    setSortStrategy(&strategy, bubbleSort);

    sortArray(arr, ARRAY_SIZE, &strategy);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    notifyObservers(arr[ARRAY_SIZE / 2]);

    return 0;
}