#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *array;
    int size;
} Array;

Array *create_array(int size) {
    Array *arr = (Array *)malloc(sizeof(Array));
    arr->array = (int *)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % MAX;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void insert_sort(Array *arr) {
    int i, key, j;
    for (i = 1; i < arr->size; i++) {
        key = arr->array[i];
        j = i - 1;
        while (j >= 0 && arr->array[j] > key) {
            arr->array[j + 1] = arr->array[j];
            j = j - 1;
        }
        arr->array[j + 1] = key;
    }
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 5;
    Array *arr = create_array(size);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    insert_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    free(arr->array);
    free(arr);
    return 0;
}