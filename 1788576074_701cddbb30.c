#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr, int max_value) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % (max_value + 1);
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void free_array(Array *arr) {
    free(arr->array);
    free(arr);
}

int main() {
    srand(time(NULL));
    int size = 10;
    int max_value = 100;

    Array *arr = create_array(size);
    fill_array(arr, max_value);

    printf("Original array: ");
    print_array(arr);

    // Bubble sort
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - 1 - i; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }

    printf("Sorted array: ");
    print_array(arr);

    free_array(arr);
    return 0;
}