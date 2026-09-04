#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* mem_alloc(size_t size);
void mem_free(void* ptr);

int main() {
    srand(time(NULL));
    int* array = (int*)mem_alloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int max = array[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("Max value: %d\n", max);

    mem_free(array);
    return 0;
}

void* mem_alloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void mem_free(void* ptr) {
    free(ptr);
}