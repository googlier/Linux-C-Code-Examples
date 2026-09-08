#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void* copy_memory(void* dest, const void* src, size_t n) {
    return memcpy(dest, src, n);
}

void* resize_memory(void* ptr, size_t old_size, size_t new_size) {
    void* new_ptr = realloc(ptr, new_size);
    if (new_ptr == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        free(ptr);
        exit(1);
    }
    return new_ptr;
}

void free_memory(void* ptr) {
    free(ptr);
}

int* generate_random_array(int size) {
    int* array = allocate_memory(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int size = ARRAY_SIZE;
    int* array = generate_random_array(size);
    printf("Original Array: ");
    print_array(array, size);

    int new_size = size + 5;
    array = resize_memory(array, size * sizeof(int), new_size * sizeof(int));
    for (int i = size; i < new_size; i++) {
        array[i] = rand() % 100;
    }
    printf("Resized Array: ");
    print_array(array, new_size);

    free_memory(array);
    return 0;
}