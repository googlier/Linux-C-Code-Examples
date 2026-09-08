#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int data[ARRAY_SIZE];
} Array;

void fillArray(Array* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

int binarySearch(Array* arr, int target) {
    int left = 0, right = ARRAY_SIZE - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr->data[mid] == target)
            return mid;
        if (arr->data[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

int main() {
    srand(time(0));
    Array arr;
    fillArray(&arr);
    int target = rand() % 100;
    int result = binarySearch(&arr, target);
    if (result != -1)
        printf("Element found at index %d\n", result);
    else
        printf("Element not found\n");
    return 0;
}