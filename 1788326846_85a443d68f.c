#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void fillArray(Array *array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 1000;
    }
    array->size = ARRAY_SIZE;
}

int binarySearch(Array *array, int target) {
    int left = 0, right = array->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (array->data[mid] == target) {
            return mid;
        } else if (array->data[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array array;
    fillArray(&array);
    int target = rand() % 1000;
    int result = binarySearch(&array, target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }
    return 0;
}