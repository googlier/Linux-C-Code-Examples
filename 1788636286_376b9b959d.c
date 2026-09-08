#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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

int linearSearch(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target)
            return i;
    }
    return -1;
}

int main() {
    srand(time(0));
    int arr[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;
    for (int i = 0; i < size; i++)
        arr[i] = rand() % 1000;

    selectionSort(arr, size);

    int target = rand() % 1000;
    int result = linearSearch(arr, size, target);

    if (result != -1)
        printf("Element found at index: %d\n", result);
    else
        printf("Element not found\n");

    return 0;
}