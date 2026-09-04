#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create(int size) {
    return malloc(size * sizeof(int));
}

void initialize(void* arr, int size) {
    int* array = (int*)arr;
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void print(void* arr, int size) {
    int* array = (int*)arr;
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void swap(void* arr, int i, int j) {
    int* array = (int*)arr;
    int temp = array[i];
    array[i] = array[j];
    array[j] = temp;
}

int partition(void* arr, int low, int high) {
    int* array = (int*)arr;
    int pivot = array[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++;
            swap(arr, i, j);
        }
    }
    swap(arr, i + 1, high);
    return (i + 1);
}

void quicksort(void* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    void* array = create(SIZE);
    initialize(array, SIZE);
    printf("Original array: ");
    print(array, SIZE);
    quicksort(array, 0, SIZE - 1);
    printf("Sorted array: ");
    print(array, SIZE);
    free(array);
    return 0;
}