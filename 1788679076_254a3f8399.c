#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void* reallocate_memory(void* ptr, size_t size) {
    void* new_ptr = realloc(ptr, size);
    if (!new_ptr) {
        fprintf(stderr, "Memory reallocation failed\n");
        free(ptr);
        exit(1);
    }
    return new_ptr;
}

void free_memory(void* ptr) {
    free(ptr);
}

int main() {
    srand(time(NULL));

    int* arr = allocate_memory(SIZE * sizeof(int));

    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int max = arr[0];
    for (int i = 1; i < SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Max value: %d\n", max);

    free_memory(arr);

    return 0;
}