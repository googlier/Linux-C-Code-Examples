#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int getRandomNumber() {
    return rand() % MAX;
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

int binarySearch(int arr[], int l, int r, int x) {
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (arr[m] == x) {
            return m;
        }
        if (arr[m] < x) {
            l = m + 1;
        } else {
            r = m - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    int arr[MAX];
    for (int i = 0; i < MAX; i++) {
        arr[i] = getRandomNumber();
    }
    bubbleSort(arr, MAX);
    int x = getRandomNumber();
    int result = binarySearch(arr, 0, MAX - 1, x);
    if (result == -1) {
        printf("Element not present in array\n");
    } else {
        printf("Element found at index %d\n", result);
    }
    return 0;
}