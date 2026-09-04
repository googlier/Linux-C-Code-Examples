#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* Allocator(size_t size) {
    return malloc(size);
}

void Deallocator(void* ptr) {
    free(ptr);
}

void* ResizeAllocator(void* ptr, size_t new_size) {
    return realloc(ptr, new_size);
}

int main() {
    srand(time(NULL));
    int size = rand() % (SIZE + 1);

    int* arr = Allocator(size * sizeof(int));
    for (int i = 0; i < size; ++i) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    size = rand() % (SIZE + 1);
    arr = ResizeAllocator(arr, size * sizeof(int));
    for (int i = 0; i < size; ++i) {
        arr[i] = rand() % 100;
    }

    printf("Resized array: ");
    for (int i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    Deallocator(arr);

    return 0;
}