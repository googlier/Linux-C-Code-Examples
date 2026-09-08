#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + rand() % (high - low + 1);
        swap(&arr[pi], &arr[high]);
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < arr[high]) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i + 1], &arr[high]);
        int pi_final = i + 1;
        quick_sort(arr, low, pi_final - 1);
        quick_sort(arr, pi_final + 1, high);
    }
}

int main() {
    srand(time(0));
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    quick_sort(arr, 0, n - 1);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}