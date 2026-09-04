#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.data = (int*)malloc(size * sizeof(int));
    arr.size = size;
    for (int i = 0; i < size; i++) {
        arr.data[i] = rand() % 1000;
    }
    return arr;
}

void destroy_array(Array* arr) {
    free(arr->data);
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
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
        int temp = arr->data[min_index];
        arr->data[min_index] = arr->data[i];
        arr->data[i] = temp;
    }
}

int main() {
    srand(time(0));
    Array arr = create_array(ARRAY_SIZE);
    printf("Original Array:\n");
    print_array(arr);
    selection_sort(&arr);
    printf("Sorted Array:\n");
    print_array(arr);
    destroy_array(&arr);
    return 0;
}