#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    arr->data = (int *)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

int binarySearch(int *arr, int size, int target) {
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    Array arr;
    int target;

    initializeArray(&arr, MAX_SIZE);
    printf("Random Array: ");
    printArray(arr);

    printf("Enter target to search: ");
    scanf("%d", &target);

    int result = binarySearch(arr.data, arr.size, target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }

    free(arr.data);
    return 0;
}