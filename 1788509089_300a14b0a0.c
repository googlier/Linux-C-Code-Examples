#include <stdio.h>
#include <stdlib.h>

void* safe_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

int main() {
    const int size = 10;
    int* array = (int*)safe_malloc(size * sizeof(int));

    for (int i = 0; i < size; ++i) {
        array[i] = rand() % 100;
    }

    for (int i = 0; i < size; ++i) {
        printf("%d ", array[i]);
    }

    free(array);
    return 0;
}