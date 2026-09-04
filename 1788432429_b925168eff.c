#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

typedef struct {
    int data[MAX_VALUE];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = rand() % MAX_VALUE;
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 1000;
    }
}

int binarySearch(Array *arr, int target) {
    int low = 0, high = arr->size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr->data[mid] == target)
            return mid;
        else if (arr->data[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array arr;
    initializeArray(&arr);

    int target = rand() % 1000;
    int result = binarySearch(&arr, target);

    if (result != -1)
        printf("Element found at index %d\n", result);
    else
        printf("Element not found\n");

    return 0;
}