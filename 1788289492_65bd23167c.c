#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* allocator(size_t size) {
    return malloc(size);
}

void deallocator(void* ptr) {
    free(ptr);
}

void* reallocator(void* ptr, size_t size) {
    return realloc(ptr, size);
}

typedef struct {
    int* data;
    size_t size;
} Array;

Array create_array(size_t size) {
    Array arr;
    arr.data = (int*)allocator(size * sizeof(int));
    arr.size = size;
    for (size_t i = 0; i < size; ++i) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

void destroy_array(Array arr) {
    deallocator(arr.data);
}

Array resize_array(Array arr, size_t new_size) {
    Array new_arr = create_array(new_size);
    size_t min_size = arr.size < new_size ? arr.size : new_size;
    for (size_t i = 0; i < min_size; ++i) {
        new_arr.data[i] = arr.data[i];
    }
    destroy_array(arr);
    return new_arr;
}

int main() {
    srand(time(NULL));
    Array my_array = create_array(ARRAY_SIZE);
    printf("Original array: ");
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        printf("%d ", my_array.data[i]);
    }
    printf("\n");

    Array resized_array = resize_array(my_array, ARRAY_SIZE * 2);
    printf("Resized array: ");
    for (size_t i = 0; i < resized_array.size; ++i) {
        printf("%d ", resized_array.data[i]);
    }
    printf("\n");

    destroy_array(resized_array);
    return 0;
}