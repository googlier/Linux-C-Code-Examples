#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *array;
} Array;

Array *create_array(int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->size = size;
    arr->array = (int *)malloc(size * sizeof(int));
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

Array *merge_sort(Array *arr) {
    if (arr->size <= 1) {
        return arr;
    }

    int mid = arr->size / 2;
    Array *left = create_array(mid);
    Array *right = create_array(arr->size - mid);

    for (int i = 0; i < mid; i++) {
        left->array[i] = arr->array[i];
    }
    for (int i = mid; i < arr->size; i++) {
        right->array[i - mid] = arr->array[i];
    }

    left = merge_sort(left);
    right = merge_sort(right);

    int i = 0, j = 0, k = 0;
    while (i < mid && j < arr->size - mid) {
        if (left->array[i] < right->array[j]) {
            arr->array[k++] = left->array[i++];
        } else {
            arr->array[k++] = right->array[j++];
        }
    }
    while (i < mid) {
        arr->array[k++] = left->array[i++];
    }
    while (j < arr->size - mid) {
        arr->array[k++] = right->array[j++];
    }

    free(left->array);
    free(left);
    free(right->array);
    free(right);

    return arr;
}

int main() {
    srand(time(NULL));

    int size = 10;
    Array *arr = create_array(size);
    printf("Original array: ");
    print_array(arr);

    arr = merge_sort(arr);
    printf("Sorted array: ");
    print_array(arr);

    free(arr->array);
    free(arr);

    return 0;
}