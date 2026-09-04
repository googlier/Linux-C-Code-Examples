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

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    int* arr = allocate_memory(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }

    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("The maximum element is: %d\n", max);

    free_memory(arr);
    return 0;
}