#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* allocate_memory(size_t size) {
    return malloc(size);
}

void free_memory(void* ptr) {
    free(ptr);
}

void* resize_memory(void* ptr, size_t new_size) {
    return realloc(ptr, new_size);
}

int* generate_array(int size) {
    int* array = (int*)allocate_memory(size * sizeof(int));
    if (array == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int* array = generate_array(SIZE);
    if (array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Original array: ");
    print_array(array, SIZE);

    int new_size = SIZE + 20;
    int* new_array = resize_memory(array, new_size * sizeof(int));
    if (new_array == NULL) {
        printf("Memory resize failed\n");
        free_memory(array);
        return 1;
    }

    for (int i = SIZE; i < new_size; i++) {
        new_array[i] = rand() % 100;
    }

    printf("Resized array: ");
    print_array(new_array, new_size);

    free_memory(new_array);
    return 0;
}