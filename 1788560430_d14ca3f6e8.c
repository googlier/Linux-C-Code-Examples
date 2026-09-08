#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    return malloc(size);
}

void deallocate_memory(void* ptr) {
    free(ptr);
}

int main() {
    srand(time(NULL));

    size_t size = rand() % 1024 + 1;
    void* memory = allocate_memory(size);

    if (memory) {
        printf("Memory allocated successfully with size: %zu\n", size);
        deallocate_memory(memory);
        printf("Memory deallocated successfully\n");
    } else {
        printf("Memory allocation failed\n");
    }

    return 0;
}