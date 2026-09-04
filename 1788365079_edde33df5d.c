#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + rand() % (high - low + 1);
        swap(&arr[pi], &arr[high]);
        pi = low;
        for (int j = low; j < high; j++) {
            if (arr[j] < arr[high]) {
                swap(&arr[pi], &arr[j]);
                pi++;
            }
        }
        swap(&arr[pi], &arr[high]);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    quicksort(arr, 0, n - 1);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}