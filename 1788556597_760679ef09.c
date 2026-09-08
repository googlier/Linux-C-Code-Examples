#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 1000;
    }
    return arr;
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void selection_sort(Array* arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->data[j] < arr->data[min_index]) {
                min_index = j;
            }
        }
        int temp = arr->data[i];
        arr->data[i] = arr->data[min_index];
        arr->data[min_index] = temp;
    }
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    Array* arr = create_array(size);
    printf("Original array:\n");
    print_array(arr);
    selection_sort(arr);
    printf("Sorted array:\n");
    print_array(arr);
    free(arr);
    return 0;
}