#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Strategy pattern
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

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i-1;
        while (j >=0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j = j-1;
        }
        arr[j+1] = key;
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

// Context
void sortArray(int arr[], int n, Strategy* strategy) {
    strategy->execute(arr, n);
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 5;
    int arr[MAX_NUM];
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    Strategy* strategy;
    int choice = rand() % 3;
    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = bubbleSort;
    } else if (choice == 1) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = insertionSort;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = selectionSort;
    }

    sortArray(arr, n, strategy);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(strategy);

    return 0;
}