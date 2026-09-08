#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void selectionSort(int arr[], int n) {
    int i, j, min_idx;
    for (i = 0; i < n-1; i++) {
        min_idx = i;
        for (j = i+1; j < n; j++)
          if (arr[j] < arr[min_idx])
            min_idx = j;
        swap(&arr[min_idx], &arr[i]);
    }
}

int linearSearch(int arr[], int n, int x) {
    for (int i = 0; i < n; i++)
        if (arr[i] == x)
            return i;
    return -1;
}

int main() {
    srand(time(0));
    int n = rand() % (MAX - 50) + 50;
    int arr[n];
    for (int i = 0; i < n; i++)
        arr[i] = rand() % MAX;
    int x = rand() % MAX;

    selectionSort(arr, n);
    int result = linearSearch(arr, n, x);

    if (result == -1)
        printf("Element is not present in array\n");
    else
        printf("Element found at index %d\n", result);

    return 0;
}