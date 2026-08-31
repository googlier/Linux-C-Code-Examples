#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(0));
    int numbers[MAX];
    int i, j, temp;

    // Generate random numbers
    for (i = 0; i < MAX; i++) {
        numbers[i] = rand() % 1000;
    }

    // Bubble sort using Strategy pattern
    void (*sortStrategy)(int[], int);
    if (rand() % 2 == 0) {
        // Bubble Sort
        sortStrategy = bubbleSort;
    } else {
        // Selection Sort
        sortStrategy = selectionSort;
    }

    (*sortStrategy)(numbers, MAX);

    // Print sorted numbers
    for (i = 0; i < MAX; i++) {
        printf("%d ", numbers[i]);
    }

    return 0;

    // Bubble Sort implementation
    void bubbleSort(int arr[], int n) {
        for (i = 0; i < n-1; i++) {
            for (j = 0; j < n-i-1; j++) {
                if (arr[j] > arr[j+1]) {
                    temp = arr[j];
                    arr[j] = arr[j+1];
                    arr[j+1] = temp;
                }
            }
        }
    }

    // Selection Sort implementation
    void selectionSort(int arr[], int n) {
        for (i = 0; i < n-1; i++) {
            int min_idx = i;
            for (j = i+1; j < n; j++) {
                if (arr[j] < arr[min_idx]) {
                    min_idx = j;
                }
            }
            temp = arr[min_idx];
            arr[min_idx] = arr[i];
            arr[i] = temp;
        }
    }
}