#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void initialize_array(int* arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(int* arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int* bubble_sort(int* arr, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    srand(time(NULL));
    int* arr = allocate_memory(SIZE * sizeof(int));
    initialize_array(arr, SIZE);
    printf("Original array: ");
    print_array(arr, SIZE);
    arr = bubble_sort(arr, SIZE);
    printf("Sorted array: ");
    print_array(arr, SIZE);
    free(arr);
    return 0;
}