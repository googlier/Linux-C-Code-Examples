#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern for sorting algorithms
typedef struct {
    void (*sort)(int arr[], int n);
} SortingStrategy;

void bubbleSort(int arr[], int n) {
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

void insertionSort(int arr[], int n) {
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

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

void sort(int arr[], int n, SortingStrategy* strategy) {
    strategy->sort(arr, n);
}

int main() {
    srand(time(0));
    int n = 10;
    int arr[n];
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    SortingStrategy strategies[] = { { bubbleSort }, { insertionSort }, { selectionSort } };
    int strategyIndex = rand() % 3;
    SortingStrategy* strategy = &strategies[strategyIndex];

    printf("Original array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sort(arr, n, strategy);

    printf("Sorted array using %s:\n", strategyIndex == 0 ? "Bubble Sort" : strategyIndex == 1 ? "Insertion Sort" : "Selection Sort");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}