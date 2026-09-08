#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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
    int arr[SIZE];
    srand(time(0));

    for(int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int* sortedArr = selectionSort(arr, SIZE);

    for(int i = 0; i < SIZE; i++) {
        printf("%d ", sortedArr[i]);
    }

    return 0;
}