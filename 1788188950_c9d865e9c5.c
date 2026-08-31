#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int* array;
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array* arr, int max_value) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % (max_value + 1);
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void free_array(Array* arr) {
    free(arr->array);
    free(arr);
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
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
    return (i + 1);
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    int size = 10;
    int max_value = 100;

    Array* arr = create_array(size);
    fill_array(arr, max_value);
    printf("Original array: ");
    print_array(arr);

    quick_sort(arr->array, 0, arr->size - 1);
    printf("Sorted array: ");
    print_array(arr);

    free_array(arr);

    return 0;
}