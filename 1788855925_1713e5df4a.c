#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int arr[MAX], n = MAX, k = 3, temp[MAX];

    // Initialize array with random values
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Copy array to temp for sorting
    for (int i = 0; i < n; i++) {
        temp[i] = arr[i];
    }

    // Implement QuickSort algorithm
    int partition(int arr[], int low, int high) {
        int pivot = arr[high];
        int i = (low - 1);

        for (int j = low; j <= high - 1; j++) {
            if (arr[j] <= pivot) {
                i++;
                int t = arr[i];
                arr[i] = arr[j];
                arr[j] = t;
            }
        }
        int t = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = t;
        return (i + 1);
    }

    void quickSort(int arr[], int low, int high) {
        if (low < high) {
            int pi = partition(arr, low, high);
            quickSort(arr, low, pi - 1);
            quickSort(arr, pi + 1, high);
        }
    }

    quickSort(temp, 0, n - 1);

    // Find the k-th largest element
    int kth_largest = temp[n - k];

    // Modify original array to contain the k-th largest element at each position
    for (int i = 0; i < n; i++) {
        arr[i] = kth_largest;
    }

    // Print the modified array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}