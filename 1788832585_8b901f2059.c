#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *arr;
    int size;
} Array;

void initialize_array(Array *arr, int size) {
    arr->size = size;
    arr->arr = (int *)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr->arr[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->arr[i]);
    }
    printf("\n");
}

int binary_search(Array *arr, int target) {
    int left = 0, right = arr->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr->arr[mid] == target) {
            return mid;
        } else if (arr->arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    Array arr;
    int size = 10, target = 42;
    initialize_array(&arr, size);
    print_array(&arr);
    int result = binary_search(&arr, target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }
    free(arr.arr);
    return 0;
}