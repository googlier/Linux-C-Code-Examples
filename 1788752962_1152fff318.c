#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

int main() {
    srand(time(NULL));

    int size = rand() % 10 + 1; // Random size between 1 and 10
    int* array = allocate_memory(size * sizeof(int));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random values between 0 and 99
    }

    printf("Array elements: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free_memory(array);

    return 0;
}