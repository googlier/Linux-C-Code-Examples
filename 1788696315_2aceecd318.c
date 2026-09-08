#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void selection_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->array[j] < arr->array[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr->array[min_idx];
        arr->array[min_idx] = arr->array[i];
        arr->array[i] = temp;
    }
}

int main() {
    srand(time(0));
    int size = 10;
    Array *arr = create_array(size);
    printf("Original Array: ");
    print_array(arr);
    selection_sort(arr);
    printf("Sorted Array: ");
    print_array(arr);
    free(arr->array);
    free(arr);
    return 0;
}