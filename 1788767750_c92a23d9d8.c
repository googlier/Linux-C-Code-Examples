#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void free_memory(void* ptr) {
    free(ptr);
}

void copy_array(int* src, int* dest, size_t size) {
    for (size_t i = 0; i < size; i++) {
        dest[i] = src[i];
    }
}

void shuffle_array(int* arr, size_t size) {
    srand(time(NULL));
    for (size_t i = size - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    size_t size = 10;
    int* arr = (int*)allocate_memory(size * sizeof(int));
    for (size_t i = 0; i < size; i++) {
        arr[i] = i + 1;
    }

    shuffle_array(arr, size);

    int* copy_arr = (int*)allocate_memory(size * sizeof(int));
    copy_array(arr, copy_arr, size);

    free_memory(arr);
    free_memory(copy_arr);

    return 0;
}