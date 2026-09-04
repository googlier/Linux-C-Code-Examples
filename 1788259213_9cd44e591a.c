#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int arr[], int size);
} Strategy;

void sortAscending(int arr[], int size) {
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

void sortDescending(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    printf("Original Array:\n");
    printArray(arr, ARRAY_SIZE);

    Strategy strategies[] = {{sortAscending}, {sortDescending}};
    int strategyIndex = rand() % 2;

    printf("Chosen Strategy: ");
    if (strategyIndex == 0) {
        printf("Sort Ascending\n");
    } else {
        printf("Sort Descending\n");
    }

    strategies[strategyIndex].execute(arr, ARRAY_SIZE);

    printf("Sorted Array:\n");
    printArray(arr, ARRAY_SIZE);

    return 0;
}