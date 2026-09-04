#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int *data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.data = (int *)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void fill_array(Array arr) {
    srand(time(NULL));
    for (int i = 0; i < arr.size; i++) {
        arr.data[i] = rand() % 100;
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Array arr, int low, int high) {
    int pivot = arr.data[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr.data[j] < pivot) {
            i++;
            swap(&arr.data[i], &arr.data[j]);
        }
    }
    swap(&arr.data[i + 1], &arr.data[high]);
    return i + 1;
}

void quick_sort(Array arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

int main() {
    Array arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    quick_sort(arr, 0, arr.size - 1);
    printf("Sorted array: ");
    print_array(arr);
    free(arr.data);
    return 0;
}