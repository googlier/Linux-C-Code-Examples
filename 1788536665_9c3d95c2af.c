#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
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

int main() {
    srand(time(0));
    int arr[10], i;
    for (i = 0; i < 10; i++)
        arr[i] = rand() % 100;
    selectionSort(arr, 10);
    for (i = 0; i < 10; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return 0;
}