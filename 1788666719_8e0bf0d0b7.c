#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int arr[], int size);
} Strategy;

// Bubble Sort
int bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return 0;
}

// Quick Sort
int quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1);
        for (int j = low; j < high; j++) {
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
    return 0;
}

// Strategy Factory
Strategy* getStrategy(char* algorithm) {
    if (strcmp(algorithm, "bubble") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = bubbleSort;
        return strategy;
    } else if (strcmp(algorithm, "quick") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = quickSort;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    char algorithm[10];
    printf("Enter sorting algorithm (bubble/quick): ");
    scanf("%s", algorithm);
    Strategy* strategy = getStrategy(algorithm);

    if (strategy) {
        strategy->execute(arr, SIZE);
        printf("Sorted array: ");
        for (int i = 0; i < SIZE; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
        free(strategy);
    } else {
        printf("Invalid algorithm\n");
    }

    return 0;
}