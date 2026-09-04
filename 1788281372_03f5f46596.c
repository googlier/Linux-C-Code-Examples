#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void init_array(Array *arr) {
    arr->size = 0;
}

void add_to_array(Array *arr, int value) {
    if (arr->size < MAX_NUM) {
        arr->data[arr->size++] = value;
    }
}

int binary_search(Array *arr, int target) {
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
    init_array(&arr);

    for (int i = 0; i < 10; i++) {
        int num = rand() % MAX_NUM;
        add_to_array(&arr, num);
    }

    int target = rand() % MAX_NUM;
    int result = binary_search(&arr, target);

    if (result != -1) {
        printf("Element found at index: %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}