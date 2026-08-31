```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void free_memory(void* ptr) {
    free(ptr);
}

void copy_memory(void* dest, const void* src, size_t size) {
    memcpy(dest, src, size);
}

int main() {
    srand(time(NULL));
    int size = rand() % 100 + 1;
    int* array = (int*)allocate_memory(size * sizeof(int));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    int* array_copy = (int*)allocate_memory(size * sizeof(int));
    copy_memory(array_copy, array, size * sizeof(int));

    free_memory(array);
    free_memory(array_copy);

    return 0;
}
```