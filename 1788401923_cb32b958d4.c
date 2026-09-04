#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Strategy Pattern
typedef struct Strategy {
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

void strategyExecute(Strategy *strategy, int arr[], int n) {
    strategy->execute(arr, n);
}

int main() {
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    int arr[size];
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }

    Strategy strategies[2];
    strategies[0].execute = bubbleSort;
    strategies[1].execute = insertionSort;

    int choice = rand() % 2;
    strategyExecute(&strategies[choice], arr, size);

    printf("Sorted array: \n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}