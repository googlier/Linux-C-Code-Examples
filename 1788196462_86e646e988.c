#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void quicksort(int arr[], int low, int high);
int partition(int arr[], int low, int high);

int main() {
    srand(time(0));
    int arr[MAX_SIZE];
    int n = 0;

    // Generate random array
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    // Get number of elements
    printf("Enter number of elements to sort (1-%d): ", MAX_SIZE);
    scanf("%d", &n);

    if (n > MAX_SIZE) {
        n = MAX_SIZE;
    }

    // Sort array using Quicksort
    quicksort(arr, 0, n - 1);

    // Print sorted array
    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int partition(int arr[], int low, int high) {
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
    return (i + 1);
}