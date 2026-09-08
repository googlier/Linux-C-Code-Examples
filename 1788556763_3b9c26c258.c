#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size);
void deallocate_memory(void* ptr);

int main() {
    srand(time(NULL));
    int size = rand() % 100 + 1;
    void* ptr = allocate_memory(size);
    if (ptr != NULL) {
        printf("Memory allocated successfully for size: %d bytes\n", size);
        deallocate_memory(ptr);
        printf("Memory deallocated successfully\n");
    } else {
        printf("Memory allocation failed\n");
    }
    return 0;
}

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    return ptr;
}

void deallocate_memory(void* ptr) {
    free(ptr);
}