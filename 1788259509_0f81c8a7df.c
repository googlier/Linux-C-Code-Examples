#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *array;
    int size;
} Array;

void initialize_array(Array *arr) {
    arr->array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
}

void populate_array(Array *arr) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void bubble_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array arr;
    initialize_array(&arr);
    populate_array(&arr);
    printf("Original array: ");
    print_array(&arr);
    bubble_sort(&arr);
    printf("Sorted array: ");
    print_array(&arr);
    free(arr.array);
    return 0;
}