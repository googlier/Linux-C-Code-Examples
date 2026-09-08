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

int binarySearch(int arr[], int l, int r, int x) {
    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (arr[mid] == x)
            return mid;

        if (arr[mid] < x)
            l = mid + 1;

        else
            r = mid - 1;
    }

    return -1;
}

int main() {
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    int arr[size];

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }

    insertionSort(arr, size);

    int x = rand() % 1000;
    int result = binarySearch(arr, 0, size - 1, x);

    if (result == -1)
        printf("Element is not present in array\n");
    else
        printf("Element found at index %d\n", result);

    return 0;
}