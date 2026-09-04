#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    srand(time(0));
    int arr[MAX_SIZE];
    int n = rand() % MAX_SIZE + 1;

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }

    insertionSort(arr, n);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}