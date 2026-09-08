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

void init_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubble_sort(int* arr, int size) {
    int temp;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int* arr = (int*)allocate_memory(sizeof(int) * SIZE);
    init_array(arr, SIZE);
    printf("Original array: ");
    print_array(arr, SIZE);
    bubble_sort(arr, SIZE);
    printf("Sorted array: ");
    print_array(arr, SIZE);
    free(arr);
    return 0;
}