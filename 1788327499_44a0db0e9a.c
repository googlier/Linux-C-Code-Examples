#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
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
    srand(time(NULL));
    int arr[MAX];
    for (int i = 0; i < MAX; i++) {
        arr[i] = rand() % MAX;
    }

    bubbleSort(arr, MAX);
    int x = arr[rand() % MAX];
    int result = binarySearch(arr, 0, MAX-1, x);

    if (result == -1)
        printf("Element not found\n");
    else
        printf("Element found at index %d\n", result);

    return 0;
}