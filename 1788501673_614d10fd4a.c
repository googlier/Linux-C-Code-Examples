#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void quick_sort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
void swap(int* a, int* b);

int main() {
    srand(time(NULL));
    int arr[10], n = 10;
    for(int i = 0; i < n; i++) arr[i] = rand() % 100;
    printf("Original array: ");
    for(int i = 0; i < n; i++) printf("%d ", arr[i]);
    quick_sort(arr, 0, n-1);
    printf("\nSorted array: ");
    for(int i = 0; i < n; i++) printf("%d ", arr[i]);
    return 0;
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi-1);
        quick_sort(arr, pi+1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high- 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}