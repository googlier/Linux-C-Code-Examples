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

void fill_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void bubble_sort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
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

    int* array = allocate_memory(ARRAY_SIZE * sizeof(int));

    fill_array(array, ARRAY_SIZE);

    printf("Original array:\n");
    print_array(array, ARRAY_SIZE);

    bubble_sort(array, ARRAY_SIZE);

    printf("Sorted array:\n");
    print_array(array, ARRAY_SIZE);

    free_memory(array);

    return 0;
}