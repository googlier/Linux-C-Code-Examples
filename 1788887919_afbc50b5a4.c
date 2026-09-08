#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

void initialize_array(Array *arr, int size) {
    arr->size = size;
    arr->elements = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

Array merge_arrays(Array *arr1, Array *arr2) {
    Array result = {NULL, arr1->size + arr2->size};
    int i = 0, j = 0, k = 0;
    while (i < arr1->size && j < arr2->size) {
        if (arr1->elements[i] < arr2->elements[j]) {
            result.elements[k++] = arr1->elements[i++];
        } else {
            result.elements[k++] = arr2->elements[j++];
        }
    }
    while (i < arr1->size) {
        result.elements[k++] = arr1->elements[i++];
    }
    while (j < arr2->size) {
        result.elements[k++] = arr2->elements[j++];
    }
    return result;
}

int main() {
    srand(time(NULL));

    Array arr1, arr2;
    initialize_array(&arr1, ARRAY_SIZE / 2);
    initialize_array(&arr2, ARRAY_SIZE / 2);

    printf("Array 1: ");
    print_array(&arr1);
    printf("Array 2: ");
    print_array(&arr2);

    Array merged = merge_arrays(&arr1, &arr2);

    printf("Merged Array: ");
    print_array(&merged);

    free(arr1.elements);
    free(arr2.elements);
    free(merged.elements);

    return 0;
}