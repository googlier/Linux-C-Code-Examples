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

void bubble_sort(int* arr, size_t size) {
    for (size_t i = 0; i < size - 1; ++i) {
        for (size_t j = 0; j < size - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int* arr = (int*)allocate_memory(SIZE * sizeof(int));
    for (size_t i = 0; i < SIZE; ++i) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    for (size_t i = 0; i < SIZE; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bubble_sort(arr, SIZE);

    printf("Sorted array: ");
    for (size_t i = 0; i < SIZE; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}