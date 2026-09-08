#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % (MAX_NUM - 5) + 5;
    int arr[n];

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % MAX_NUM;
    }

    printf("Original array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Randomly choose between Bubble Sort and Quick Sort
    if (rand() % 2 == 0) {
        bubbleSort(arr, n);
        printf("Sorted array using Bubble Sort:\n");
    } else {
        quickSort(arr, 0, n - 1);
        printf("Sorted array using Quick Sort:\n");
    }

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}