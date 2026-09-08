#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void init_array(Array *arr, int count) {
    arr->size = count;
    for (int i = 0; i < count; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array *merge_arrays(Array *arr1, Array *arr2) {
    Array *result = (Array *)malloc(sizeof(Array));
    int i = 0, j = 0, k = 0;
    while (i < arr1->size && j < arr2->size) {
        if (arr1->data[i] < arr2->data[j]) {
            result->data[k++] = arr1->data[i++];
        } else {
            result->data[k++] = arr2->data[j++];
        }
    }
    while (i < arr1->size) {
        result->data[k++] = arr1->data[i++];
    }
    while (j < arr2->size) {
        result->data[k++] = arr2->data[j++];
    }
    result->size = k;
    return result;
}

int main() {
    srand(time(NULL));

    Array arr1, arr2;
    init_array(&arr1, ARRAY_SIZE / 2);
    init_array(&arr2, ARRAY_SIZE / 2);

    printf("Array 1: ");
    print_array(&arr1);

    printf("Array 2: ");
    print_array(&arr2);

    Array *merged = merge_arrays(&arr1, &arr2);

    printf("Merged Array: ");
    print_array(merged);

    free(merged);

    return 0;
}