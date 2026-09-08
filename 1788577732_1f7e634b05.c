#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* create_object(size_t size) {
    void* obj = malloc(size);
    if (obj == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return obj;
}

void destroy_object(void* obj) {
    free(obj);
}

void* copy_object(void* src, size_t size) {
    void* dest = create_object(size);
    memcpy(dest, src, size);
    return dest;
}

void* clone_object(void* obj, size_t size) {
    return copy_object(obj, size);
}

void* create_random_array(int size) {
    int* array = create_object(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void destroy_random_array(int* array) {
    destroy_object(array);
}

void* copy_random_array(int* src, int size) {
    return copy_object(src, size * sizeof(int));
}

void* clone_random_array(int* array, int size) {
    return copy_random_array(array, size);
}

int main() {
    int* original_array = create_random_array(ARRAY_SIZE);
    int* copied_array = copy_random_array(original_array, ARRAY_SIZE);
    int* cloned_array = clone_random_array(original_array, ARRAY_SIZE);

    printf("Original array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", original_array[i]);
    }
    printf("\n");

    printf("Copied array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", copied_array[i]);
    }
    printf("\n");

    printf("Cloned array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", cloned_array[i]);
    }
    printf("\n");

    destroy_random_array(original_array);
    destroy_random_array(copied_array);
    destroy_random_array(cloned_array);

    return 0;
}