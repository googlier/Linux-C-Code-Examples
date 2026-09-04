#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    size_t length;
} Array;

Array* create_array(size_t length) {
    Array *arr = (Array*) malloc(sizeof(Array));
    arr->array = (int*) malloc(length * sizeof(int));
    arr->length = length;
    return arr;
}

void fill_array(Array *arr) {
    for (size_t i = 0; i < arr->length; i++) {
        arr->array[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (size_t i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void quick_sort(int *array, size_t left, size_t right) {
    if (left < right) {
        size_t pivot = left;
        for (size_t i = left + 1; i <= right; i++) {
            if (array[i] < array[left]) {
                pivot++;
                int temp = array[pivot];
                array[pivot] = array[i];
                array[i] = temp;
            }
        }
        int temp = array[left];
        array[left] = array[pivot];
        array[pivot] = temp;
        quick_sort(array, left, pivot - 1);
        quick_sort(array, pivot + 1, right);
    }
}

int main() {
    srand(time(NULL));
    size_t length = 10;
    Array *arr = create_array(length);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    quick_sort(arr->array, 0, arr->length - 1);
    printf("Sorted array: ");
    print_array(arr);
    free(arr->array);
    free(arr);
    return 0;
}