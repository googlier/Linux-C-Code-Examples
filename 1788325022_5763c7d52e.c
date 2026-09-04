#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % MAX;
    }
    return arr;
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

int partition(Array *arr, int low, int high) {
    int pivot = arr->data[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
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
    return i + 1;
}

void quicksort(Array *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 5;
    Array *arr = create_array(size);
    printf("Original array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
    quicksort(arr, 0, arr->size - 1);
    printf("Sorted array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
    destroy_array(arr);
    return 0;
}