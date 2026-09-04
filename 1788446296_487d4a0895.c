#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
    return arr;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void insert_sort(int *arr, int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void apply_sort(Array *arr) {
    insert_sort(arr->data, arr->size);
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 5;
    Array *arr = create_array(size);
    printf("Original array:\n");
    print_array(arr);
    apply_sort(arr);
    printf("Sorted array:\n");
    print_array(arr);
    free(arr->data);
    free(arr);
    return 0;
}