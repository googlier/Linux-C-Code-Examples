#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void initialize_array(void* arr, int size) {
    int* array = (int*)arr;
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }
}

void* quick_sort(void* arr, int low, int high) {
    int* array = (int*)arr;
    if (low < high) {
        int pi = partition(array, low, high);
        quick_sort(array, low, pi - 1);
        quick_sort(array, pi + 1, high);
    }
    return arr;
}

int partition(void* arr, int low, int high) {
    int* array = (int*)arr;
    int pivot = array[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++;
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }
    int temp = array[i + 1];
    array[i + 1] = array[high];
    array[high] = temp;
    return (i + 1);
}

int main() {
    srand(time(NULL));
    void* arr = create_array(SIZE);
    initialize_array(arr, SIZE);
    quick_sort(arr, 0, SIZE - 1);
    free(arr);
    return 0;
}