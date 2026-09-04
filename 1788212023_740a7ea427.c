#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int* arr, int size);
} Strategy;

void bubbleSort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selectionSort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    printArray(arr, ARRAY_SIZE);

    Strategy sortStrategy;
    int choice = rand() % 2;
    if (choice == 0) {
        sortStrategy.execute = bubbleSort;
    } else {
        sortStrategy.execute = selectionSort;
    }

    printf("Selected sort algorithm: ");
    if (choice == 0) {
        printf("Bubble Sort\n");
    } else {
        printf("Selection Sort\n");
    }

    sortStrategy.execute(arr, ARRAY_SIZE);

    printf("Sorted array: ");
    printArray(arr, ARRAY_SIZE);

    return 0;
}