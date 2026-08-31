```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* allocate_memory(int size) {
    return malloc(size);
}

void free_memory(void* ptr) {
    free(ptr);
}

typedef struct {
    int* data;
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)allocate_memory(sizeof(Array));
    arr->data = (int*)allocate_memory(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroy_array(Array* arr) {
    free_memory(arr->data);
    free_memory(arr);
}

void fill_array_with_random_numbers(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubble_sort(Array* arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array* arr = create_array(MAX_SIZE);
    fill_array_with_random_numbers(arr);
    printf("Original array:\n");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array:\n");
    print_array(arr);
    destroy_array(arr);
    return 0;
}
```