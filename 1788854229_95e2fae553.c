#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

void* create_array(size_t size, size_t element_size) {
    return allocate_memory(size * element_size);
}

void destroy_array(void* array) {
    free_memory(array);
}

void fill_array(void* array, size_t size, size_t element_size, int value) {
    char* ptr = (char*)array;
    for (size_t i = 0; i < size * element_size; i += element_size) {
        for (size_t j = 0; j < element_size; j++) {
            ptr[i + j] = (char)value;
        }
    }
}

void print_array(void* array, size_t size, size_t element_size) {
    char* ptr = (char*)array;
    for (size_t i = 0; i < size * element_size; i += element_size) {
        printf("%d ", (int)ptr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int* array = create_array(SIZE, sizeof(int));
    fill_array(array, SIZE, sizeof(int), rand() % 100);
    print_array(array, SIZE, sizeof(int));
    destroy_array(array);
    return 0;
}