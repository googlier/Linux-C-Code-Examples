#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int arr[SIZE];
    int i, j, temp;

    // Populate array with random numbers
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Implement QuickSort using Hoare partition scheme
    void quicksort(int arr[], int low, int high) {
        if (low < high) {
            int pivot = arr[low];
            int i = low - 1, j = high + 1;
            while (1) {
                do {
                    i++;
                } while (arr[i] < pivot);
                do {
                    j--;
                } while (arr[j] > pivot);
                if (i >= j) break;
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
            quicksort(arr, low, j);
            quicksort(arr, j + 1, high);
        }
    }

    quicksort(arr, 0, SIZE - 1);

    // Print sorted array
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}