#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % MAX;
    }
    return arr;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

int binary_search(Array *arr, int target) {
    int left = 0;
    int right = arr->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr->elements[mid] == target) {
            return mid;
        } else if (arr->elements[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int size = rand() % 20 + 5;
    Array *arr = create_array(size);
    printf("Random Array: ");
    print_array(arr);
    int target = rand() % MAX;
    int index = binary_search(arr, target);
    if (index != -1) {
        printf("Element %d found at index %d\n", target, index);
    } else {
        printf("Element %d not found\n", target);
    }
    free(arr->elements);
    free(arr);
    return 0;
}