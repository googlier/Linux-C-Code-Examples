#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    void* memory = malloc(size);
    if (memory == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return memory;
}

void free_memory(void* memory) {
    free(memory);
}

int main() {
    srand(time(0));
    int size = rand() % 1000 + 1;
    char* buffer = allocate_memory(size);

    for (int i = 0; i < size; i++) {
        buffer[i] = rand() % 26 + 'a';
    }

    printf("Random string: %s\n", buffer);

    free_memory(buffer);
    return 0;
}