#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Strategy Pattern
typedef struct Strategy {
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

void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pi = low;
        int i, j;
        int temp;
        for (i = low, j = high; i < j;) {
            while (arr[i] <= arr[pi] && i < high) i++;
            while (arr[j] > arr[pi]) j--;
            if (i < j) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        temp = arr[pi];
        arr[pi] = arr[j];
        arr[j] = temp;
        quickSort(arr, low, j - 1);
        quickSort(arr, j + 1, high);
    }
}

void strategyExecute(Strategy* strategy, int* arr) {
    strategy->execute(arr);
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    Strategy bubbleStrategy = {bubbleSort};
    Strategy quickStrategy = {quickSort};

    printf("Original array:\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Bubble sort:\n");
    strategyExecute(&bubbleStrategy, arr);
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    printf("Quick sort:\n");
    strategyExecute(&quickStrategy, arr);
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}