#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void* my_realloc(void* ptr, size_t size) {
    void* new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(1);
    }
    return new_ptr;
}

void my_free(void* ptr) {
    free(ptr);
}

int main() {
    srand(time(NULL));
    int* arr = (int*)my_malloc(SIZE * sizeof(int));

    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int* new_arr = (int*)my_realloc(arr, 2 * SIZE * sizeof(int));

    for (int i = SIZE; i < 2 * SIZE; i++) {
        new_arr[i] = rand() % 100;
    }

    printf("Reallocated array:\n");
    for (int i = 0; i < 2 * SIZE; i++) {
        printf("%d ", new_arr[i]);
    }
    printf("\n");

    my_free(new_arr);

    return 0;
}