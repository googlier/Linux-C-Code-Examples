#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

Array* create_array() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = 0;
    return arr;
}

void add_element(Array* arr, int element) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = element;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        int i = left, j = mid + 1, k = 0;
        int temp[ARRAY_SIZE];
        while (i <= mid && j <= right) {
            if (arr[i] <= arr[j]) {
                temp[k++] = arr[i++];
            } else {
                temp[k++] = arr[j++];
            }
        }
        while (i <= mid) {
            temp[k++] = arr[i++];
        }
        while (j <= right) {
            temp[k++] = arr[j++];
        }
        for (i = left, k = 0; i <= right; i++, k++) {
            arr[i] = temp[k];
        }
    }
}

int main() {
    srand(time(0));
    Array* arr = create_array();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(arr, rand() % 100);
    }
    printf("Original Array:\n");
    print_array(arr);
    merge_sort(arr->data, 0, arr->size - 1);
    printf("Sorted Array:\n");
    print_array(arr);
    free(arr);
    return 0;
}