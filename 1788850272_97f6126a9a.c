#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*) malloc(sizeof(Array));
    arr->data = (int*) malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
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

void bubble_sort(int *arr, int size) {
    for(int i = 0; i < size-1; i++) {
        for(int j = 0; j < size-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array(SIZE);
    fill_array(arr);
    printf("Unsorted array: ");
    print_array(arr);
    bubble_sort(arr->data, arr->size);
    printf("Sorted array: ");
    print_array(arr);
    free(arr->data);
    free(arr);
    return 0;
}