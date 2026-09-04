#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    return malloc(size);
}

void free_memory(void* ptr) {
    free(ptr);
}

int main() {
    srand(time(NULL));
    size_t size = rand() % 1024 + 1;
    void* ptr = allocate_memory(size);
    if (ptr != NULL) {
        printf("Memory allocated successfully\n");
        free_memory(ptr);
        printf("Memory freed successfully\n");
    } else {
        printf("Memory allocation failed\n");
    }
    return 0;
}