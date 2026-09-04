#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int* selectionSort(int arr[], int n) {
    int i, j, min_idx, temp;

    for (i = 0; i < n-1; i++) {
        min_idx = i;
        for (j = i+1; j < n; j++)
            if (arr[j] < arr[min_idx])
                min_idx = j;

        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
    return arr;
}

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    int arr[MAX];

    for (int i = 0; i < n; i++)
        arr[i] = rand() % MAX;

    printf("Original array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    int* sortedArr = selectionSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", sortedArr[i]);
    printf("\n");

    return 0;
}