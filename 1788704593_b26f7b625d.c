#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int* generate_random_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX_NUM;
    }
    return array;
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int partition(int* array, int low, int high) {
    int pivot = array[high];
    int i = (low - 1);
    for (int j = low; j < high; j++) {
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

void quick_sort(int* array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quick_sort(array, low, pi - 1);
        quick_sort(array, pi + 1, high);
    }
}

int main() {
    int size = 10;
    int* array = generate_random_array(size);
    printf("Original array: ");
    print_array(array, size);
    quick_sort(array, 0, size - 1);
    printf("Sorted array: ");
    print_array(array, size);
    free(array);
    return 0;
}