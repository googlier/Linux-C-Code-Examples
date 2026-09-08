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
    if (ptr != NULL) {
        free(ptr);
    }
}

int main() {
    srand(time(NULL));

    int size = rand() % 100 + 1;
    int* array = (int*)allocate_memory(size * sizeof(int));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }

    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("Maximum value in array: %d\n", max);

    free_memory(array);

    return 0;
}