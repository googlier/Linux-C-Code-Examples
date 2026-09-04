#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void fillArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
}

int binarySearch(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target)
            return mid;
        if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

int main() {
    srand(time(0));
    int size = 10;
    int arr[MAX];
    int target = rand() % MAX;

    fillArray(arr, size);
    printf("Array: ");
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int result = binarySearch(arr, size, target);
    if(result != -1)
        printf("Element %d found at index %d\n", target, result);
    else
        printf("Element %d not found in array\n", target);

    return 0;
}