#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++)
            if (arr[j] < arr[min_idx])
                min_idx = j;
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    int arr[MAX];
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100;

    selectionSort(arr, n);

    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}