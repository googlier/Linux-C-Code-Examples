#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int *array;
    int length;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->length = size;
    return arr;
}

void fillArray(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->length; i++) {
        arr->array[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int binarySearch(Array *arr, int target) {
    int left = 0, right = arr->length - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr->array[mid] == target) {
            return mid;
        }
        if (arr->array[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    Array *arr = createArray(SIZE);
    fillArray(arr);
    printf("Array: ");
    printArray(arr);
    int target = rand() % 100;
    int result = binarySearch(arr, target);
    if (result != -1) {
        printf("Target %d found at index %d\n", target, result);
    } else {
        printf("Target %d not found\n", target);
    }
    free(arr->array);
    free(arr);
    return 0;
}