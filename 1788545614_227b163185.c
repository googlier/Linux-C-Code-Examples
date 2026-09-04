#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Strategy
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void bubbleSort(int* arr) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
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
        int pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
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

void printArray(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
    printf("Original array: ");
    printArray(arr);
    Strategy strategy;
    int choice;
    printf("Choose sorting algorithm (1 for Bubble Sort, 2 for Quick Sort): ");
    scanf("%d", &choice);
    if (choice == 1) {
        strategy.execute = bubbleSort;
    } else if (choice == 2) {
        strategy.execute = quickSort;
    } else {
        printf("Invalid choice. Using Bubble Sort by default.\n");
        strategy.execute = bubbleSort;
    }
    strategy.execute(arr);
    printf("Sorted array: ");
    printArray(arr);
    return 0;
}