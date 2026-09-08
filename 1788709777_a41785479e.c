#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int* data;
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 10000;
    }
}

void free_array(Array* arr) {
    free(arr->data);
    free(arr);
}

void quicksort(int* arr, int low, int high) {
    if (low < high) {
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
        int pi = i + 1;
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    Array* arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    quicksort(arr->data, 0, arr->size - 1);
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
    free_array(arr);
    return 0;
}