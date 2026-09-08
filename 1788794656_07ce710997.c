#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array() {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
    return arr;
}

void fill_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int partition(Array *arr, int low, int high) {
    int pivot = arr->data[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr->data[j] < pivot) {
            i++;
            int temp = arr->data[i];
            arr->data[i] = arr->data[j];
            arr->data[j] = temp;
        }
    }
    int temp = arr->data[i + 1];
    arr->data[i + 1] = arr->data[high];
    arr->data[high] = temp;
    return (i + 1);
}

void quick_sort(Array *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array();
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    quick_sort(arr, 0, arr->size - 1);
    printf("Sorted array: ");
    print_array(arr);
    free(arr->data);
    free(arr);
    return 0;
}