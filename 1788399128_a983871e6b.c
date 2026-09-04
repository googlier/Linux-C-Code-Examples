#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void fill_array_with_random(int* arr, int size) {
    srand(time(NULL));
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

int find_max(int* arr, int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    int* arr = (int*)allocate_memory(ARRAY_SIZE * sizeof(int));
    fill_array_with_random(arr, ARRAY_SIZE);
    printf("Array: ");
    print_array(arr, ARRAY_SIZE);
    int max = find_max(arr, ARRAY_SIZE);
    printf("Max value: %d\n", max);
    free(arr);
    return 0;
}