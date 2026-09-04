#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void shuffle(int* arr, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int* arr = allocate_memory(SIZE * sizeof(int));
    for (size_t i = 0; i < SIZE; i++) {
        arr[i] = i + 1;
    }
    shuffle(arr, SIZE);
    for (size_t i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    free(arr);
    return 0;
}