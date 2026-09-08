#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int length;
} Array;

Array *create_array(int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->array = (int *)malloc(size * sizeof(int));
    arr->length = size;
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % 100;
    }
    return arr;
}

void destroy_array(Array *arr) {
    free(arr->array);
    free(arr);
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void bubble_sort(Array *arr) {
    int n = arr->length;
    int swapped;
    for (int i = 0; i < n - 1; i++) {
        swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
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
    srand(time(0));
    Array *arr = create_array(SIZE);
    printf("Original array: ");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    destroy_array(arr);
    return 0;
}