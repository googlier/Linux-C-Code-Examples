#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void quickSort(int arr[], int low, int high) {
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
        int pi2 = i + 1;
        int k = 1;
        while (k < (high - low + 1)) {
            if (arr[low + k] > arr[pi2]) {
                int j = high;
                while (j > pi2) {
                    swap(&arr[j], &arr[j - 1]);
                    j--;
                }
                arr[pi2] = arr[low + k];
                pi2++;
            }
            k++;
        }
    }
}

int main() {
    srand(time(NULL));
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    quickSort(arr, 0, n - 1);
    printf("Sorted array: \n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    return 0;
}