#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }

    // Using Strategy Design Pattern to define a sorting strategy
    void (*sortStrategy)(int[], int);
    int choice = rand() % 2;
    if (choice == 0) {
        // Bubble Sort
        sortStrategy = [](int arr[], int n) {
            for (int i = 0; i < n-1; i++) {
                for (int j = 0; j < n-i-1; j++) {
                    if (arr[j] > arr[j+1]) {
                        int temp = arr[j];
                        arr[j] = arr[j+1];
                        arr[j+1] = temp;
                    }
                }
            }
        };
    } else {
        // Quick Sort
        sortStrategy = [](int arr[], int low, int high) {
            if (low < high) {
                int pi = low + rand() % (high - low);
                int temp = arr[pi];
                arr[pi] = arr[high];
                arr[high] = temp;

                int pivot = arr[high];
                int i = low - 1;

                for (int j = low; j <= high - 1; j++) {
                    if (arr[j] < pivot) {
                        i++;
                        temp = arr[i];
                        arr[i] = arr[j];
                        arr[j] = temp;
                    }
                }
                temp = arr[i + 1];
                arr[i + 1] = arr[high];
                arr[high] = temp;

                pi = i + 1;
                sortStrategy(arr, low, pi - 1);
                sortStrategy(arr, pi + 1, high);
            }
        };
    }

    sortStrategy(array, 0, ARRAY_SIZE - 1);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}