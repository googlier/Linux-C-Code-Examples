#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *arr;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->arr = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->arr[i] = rand() % 100;
    }
    return arr;
}

void destroy_array(Array *arr) {
    free(arr->arr);
    free(arr);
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
    srand(time(0));
    Array *arr = create_array(10);
    print_array(arr);
    int target = rand() % 100;
    printf("Searching for %d\n", target);
    int result = binary_search(arr, target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }
    destroy_array(arr);
    return 0;
}