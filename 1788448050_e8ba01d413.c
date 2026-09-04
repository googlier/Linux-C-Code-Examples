#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void init_array(Array *arr, int size) {
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
}

void bubble_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array arr;
    int size = rand() % 10 + 1;
    init_array(&arr, size);
    printf("Original array: ");
    print_array(&arr);
    bubble_sort(&arr);
    printf("Sorted array: ");
    print_array(&arr);
    return 0;
}