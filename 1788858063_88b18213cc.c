#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void initializeArray(Array *arr, int size) {
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

int binarySearch(Array *arr, int target) {
    int left = 0, right = arr->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr->data[mid] == target) {
            return mid;
        } else if (arr->data[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array arr;
    int size = 20;
    initializeArray(&arr, size);
    int target = arr.data[rand() % size];
    int result = binarySearch(&arr, target);
    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\nTarget: %d\n", target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }
    return 0;
}