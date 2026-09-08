#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void* reallocate_memory(void* ptr, size_t size) {
    void* new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(1);
    }
    return new_ptr;
}

void free_memory(void* ptr) {
    free(ptr);
}

int main() {
    srand(time(NULL));

    int size = rand() % 100 + 1;
    int* array = (int*)allocate_memory(size * sizeof(int));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }

    int* new_array = (int*)reallocate_memory(array, size * 2 * sizeof(int));

    for (int i = size; i < size * 2; i++) {
        new_array[i] = rand() % 1000;
    }

    printf("Original array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", new_array[i]);
    }
    printf("\n");

    printf("New array: ");
    for (int i = 0; i < size * 2; i++) {
        printf("%d ", new_array[i]);
    }
    printf("\n");

    free_memory(new_array);

    return 0;
}