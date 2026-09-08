#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int *data;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->data = (int*)malloc(size * sizeof(int));
    return arr;
}

void fill_array(Array *arr) {
    srand(time(NULL));
    for(int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array *arr) {
    int n = arr->size;
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(arr->data[j] > arr->data[j+1]) {
                swap(&arr->data[j], &arr->data[j+1]);
            }
        }
    }
}

int main() {
    Array *arr = create_array(10);
    fill_array(arr);
    printf("Original Array: ");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted Array: ");
    print_array(arr);
    free(arr->data);
    free(arr);
    return 0;
}