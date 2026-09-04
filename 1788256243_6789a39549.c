#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

void insert_sort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = min + rand() % (max - min + 1);
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void free_array(Array *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    int size = 10;
    Array *arr = create_array(size);
    fill_array(arr, 1, 100);
    printf("Original array:\n");
    print_array(arr);
    insert_sort(arr->data, arr->size);
    printf("Sorted array:\n");
    print_array(arr);
    free_array(arr);
    return 0;
}