#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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
    int arr[MAX], n = MAX, i;
    for (i = 0; i < n; i++)
        arr[i] = rand() % 1000;
    selectionSort(arr, n);
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    return 0;
}