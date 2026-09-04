#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    return malloc(size);
}

void deallocate_memory(void* ptr) {
    free(ptr);
}

void* safe_realloc(void* ptr, size_t size) {
    void* new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        free(ptr);
    }
    return new_ptr;
}

int main() {
    srand(time(NULL));
    size_t size = rand() % 1024 + 1;
    void* ptr = allocate_memory(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    // Simulate using the allocated memory
    // ...
    size_t new_size = rand() % 2048 + 1;
    ptr = safe_realloc(ptr, new_size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        return 1;
    }
    // Simulate using the reallocated memory
    // ...
    deallocate_memory(ptr);
    return 0;
}