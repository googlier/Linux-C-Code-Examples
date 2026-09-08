#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy interface
typedef struct {
    void (*execute)(int*);
} Strategy;

// Concrete strategy 1: Bubble Sort
void bubbleSort(int* arr) {
    int i, j;
    for (i = 0; i < SIZE - 1; i++) {
        for (j = 0; j < SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Concrete strategy 2: Quick Sort
void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1), j;
        for (j = low; j <= high - 1; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Context
void context(Strategy* strategy, int* arr) {
    strategy->execute(arr);
}

int main() {
    srand(time(0));
    int arr[SIZE], i;
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    Strategy strategy1 = { .execute = bubbleSort };
    Strategy strategy2 = { .execute = quickSort };

    printf("Array after Bubble Sort: ");
    context(&strategy1, arr);
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Array after Quick Sort: ");
    context(&strategy2, arr);
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}