#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubbleSort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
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
        int m = l + (r-l)/2;
        if (arr[m] == x)
            return m;
        if (arr[m] < x)
            l = m + 1;
        else
            r = m - 1;
    }
    return -1;
}

int main() {
    srand(time(0));
    int n = 10;
    int arr[n];
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100;
    
    bubbleSort(arr, n);
    
    int x = arr[n/2];
    int result = binarySearch(arr, 0, n-1, x);
    
    if (result != -1)
        printf("Element %d is present at index %d\n", x, result);
    else
        printf("Element is not present in array\n");
    
    return 0;
}