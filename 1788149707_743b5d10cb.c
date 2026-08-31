#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int size;
    int array[MAX];
} Array;

void init_array(Array *arr) {
    arr->size = rand() % 50 + 1;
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

void selection_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->array[j] < arr->array[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr->array[min_idx];
        arr->array[min_idx] = arr->array[i];
        arr->array[i] = temp;
    }
}

int main() {
    srand(time(NULL));
    Array arr;
    init_array(&arr);
    printf("Original array: ");
    print_array(&arr);
    selection_sort(&arr);
    printf("Sorted array: ");
    print_array(&arr);
    return 0;
}