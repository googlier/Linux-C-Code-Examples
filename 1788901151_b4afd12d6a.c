#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
}

void print_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

void selection_sort(int *arr, int size) {
    for(int i = 0; i < size-1; i++) {
        int min_index = i;
        for(int j = i+1; j < size; j++) {
            if(arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        int temp = arr[min_index];
        arr[min_index] = arr[i];
        arr[i] = temp;
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array(10);
    fill_array(arr);
    printf("Original array:\n");
    print_array(arr);
    selection_sort(arr->data, arr->size);
    printf("Sorted array:\n");
    print_array(arr);
    destroy_array(arr);
    return 0;
}