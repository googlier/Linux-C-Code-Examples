#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int generateRandomNumber(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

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
        int m = l + (r - l) / 2;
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
    srand(time(NULL));
    int arr[SIZE];
    int target;
    
    for (int i = 0; i < SIZE; i++) {
        arr[i] = generateRandomNumber(1, 100);
    }
    
    bubbleSort(arr, SIZE);
    
    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    printf("Enter target number: ");
    scanf("%d", &target);
    
    int result = binarySearch(arr, 0, SIZE-1, target);
    
    if (result == -1) {
        printf("Element not found\n");
    } else {
        printf("Element found at index %d\n", result);
    }
    
    return 0;
}