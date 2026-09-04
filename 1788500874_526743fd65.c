#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void initialize_array(int* array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void print_array(int* array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void bubble_sort(int* array, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int* array = (int*)allocate_memory(ARRAY_SIZE * sizeof(int));
    initialize_array(array, ARRAY_SIZE);
    printf("Unsorted array:\n");
    print_array(array, ARRAY_SIZE);
    bubble_sort(array, ARRAY_SIZE);
    printf("Sorted array:\n");
    print_array(array, ARRAY_SIZE);
    free(array);
    return 0;
}