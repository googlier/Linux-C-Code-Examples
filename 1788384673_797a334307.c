#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void selectionSort(int arr[], int n) {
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
}

int main() {
    srand(time(NULL));
    int arr[SIZE], i;
    for (i = 0; i < SIZE; i++)
        arr[i] = rand() % 100;
    printf("Original array: ");
    for (i = 0; i < SIZE; i++)
        printf("%d ", arr[i]);
    selectionSort(arr, SIZE);
    printf("\nSorted array: ");
    for (i = 0; i < SIZE; i++)
        printf("%d ", arr[i]);
    return 0;
}