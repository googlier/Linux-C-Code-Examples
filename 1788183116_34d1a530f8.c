#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

Array* create_array() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low;
        int pivot = arr[high];
        for (int i = low; i < high; i++) {
            if (arr[i] < pivot) {
                int temp = arr[i];
                arr[i] = arr[pi];
                arr[pi] = temp;
                pi++;
            }
        }
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void sort_array(Array* arr) {
    quicksort(arr->data, 0, arr->size - 1);
}

int main() {
    srand(time(NULL));
    Array* arr = create_array();
    printf("Original Array:\n");
    print_array(arr);
    sort_array(arr);
    printf("Sorted Array:\n");
    print_array(arr);
    free(arr);
    return 0;
}