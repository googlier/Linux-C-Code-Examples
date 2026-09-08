#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void bubble_sort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int binary_search(int arr[], int n, int x) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == x)
            return mid;
        if (arr[mid] < x)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int main() {
    srand(time(0));
    int arr[SIZE];
    int i, x, result;
    for (i = 0; i < SIZE; i++)
        arr[i] = rand() % 100;
    bubble_sort(arr, SIZE);
    printf("Sorted array: ");
    for (i = 0; i < SIZE; i++)
        printf("%d ", arr[i]);
    printf("\nEnter number to search: ");
    scanf("%d", &x);
    result = binary_search(arr, SIZE, x);
    if (result != -1)
        printf("Element found at index %d", result);
    else
        printf("Element not found");
    return 0;
}