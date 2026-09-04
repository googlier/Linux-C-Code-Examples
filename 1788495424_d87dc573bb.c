#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void free_memory(void* ptr) {
    free(ptr);
}

void initialize_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }
}

void bubble_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int* arr = allocate_memory(sizeof(int) * ARRAY_SIZE);
    initialize_array(arr, ARRAY_SIZE);
    printf("Unsorted array:\n");
    print_array(arr, ARRAY_SIZE);
    bubble_sort(arr, ARRAY_SIZE);
    printf("Sorted array:\n");
    print_array(arr, ARRAY_SIZE);
    free_memory(arr);
    return 0;
}