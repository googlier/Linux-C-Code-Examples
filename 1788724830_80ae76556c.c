#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void print_dynamic_array(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void free_dynamic_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void bubble_sort(DynamicArray *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = create_dynamic_array(ARRAY_SIZE);
    printf("Original array:\n");
    print_dynamic_array(arr);
    bubble_sort(arr);
    printf("Sorted array:\n");
    print_dynamic_array(arr);
    free_dynamic_array(arr);
    return 0;
}