#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy pattern
typedef struct {
    void (*execute)(int*, int);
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
        strategy->execute = bubbleSort;
    } else {
        strategy->execute = insertionSort;
    }
}

void sortArray(int* arr, int n, Strategy* strategy) {
    strategy->execute(arr, n);
}

int main() {
    srand(time(0));
    int* arr = (int*)malloc(SIZE * sizeof(int));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Strategy strategy;
    int choice = rand() % 2 + 1;
    setStrategy(&strategy, choice);

    sortArray(arr, SIZE, &strategy);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}