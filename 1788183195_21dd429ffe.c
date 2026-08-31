#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % MAX_NUM;
    }
    return arr;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->elements);
    free(arr);
}

Array* bubble_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->elements[j] > arr->elements[j + 1]) {
                int temp = arr->elements[j];
                arr->elements[j] = arr->elements[j + 1];
                arr->elements[j + 1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    srand(time(0));
    Array *arr = create_array(10);
    printf("Original array: ");
    print_array(arr);
    arr = bubble_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    destroy_array(arr);
    return 0;
}