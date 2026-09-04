#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int* data;
    int length;
} Array;

Array* create_array(int length) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(length * sizeof(int));
    arr->length = length;
    for (int i = 0; i < length; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_array(Array* arr) {
    free(arr->data);
    free(arr);
}

void quick_sort(int* arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    Array* arr = create_array(SIZE);
    printf("Original Array: ");
    print_array(arr);
    quick_sort(arr->data, 0, arr->length - 1);
    printf("Sorted Array: ");
    print_array(arr);
    destroy_array(arr);
    return 0;
}