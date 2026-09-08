#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int* data;
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array* arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                swap(&arr->data[j], &arr->data[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int size = 10;
    Array* arr = create_array(size);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    free(arr->data);
    free(arr);
    return 0;
}