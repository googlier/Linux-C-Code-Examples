#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

void initialize_array(Array *arr) {
    arr->array = (int *)malloc(arr->size * sizeof(int));
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void display_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void bubble_sort(Array *arr) {
    int swapped;
    for (int i = 0; i < arr->size - 1; i++) {
        swapped = 0;
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    srand(time(NULL));
    Array arr = {NULL, ARRAY_SIZE};
    initialize_array(&arr);
    printf("Original array:\n");
    display_array(&arr);
    bubble_sort(&arr);
    printf("Sorted array:\n");
    display_array(&arr);
    free(arr.array);
    return 0;
}