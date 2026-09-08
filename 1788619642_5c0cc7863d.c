#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void bubble_sort(int arr[], int n) {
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

int binary_search(int arr[], int l, int r, int x) {
    if (r >= l) {
        int mid = l + (r - l) / 2;
        if (arr[mid] == x) {
            return mid;
        }
        if (arr[mid] > x) {
            return binary_search(arr, l, mid - 1, x);
        }
        return binary_search(arr, mid + 1, r, x);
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
    bubble_sort(arr, size);
    int target = rand() % 1000;
    int result = binary_search(arr, 0, size - 1, target);
    if (result == -1) {
        printf("Element is not present in array\n");
    } else {
        printf("Element is present at index %d\n", result);
    }
    return 0;
}