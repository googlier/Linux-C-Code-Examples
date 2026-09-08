#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

void* malloc_and_check(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

Array* create_array(int size) {
    Array *array = (Array*)malloc_and_check(sizeof(Array));
    array->elements = (int*)malloc_and_check(size * sizeof(int));
    array->size = size;
    return array;
}

void fill_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

void* realloc_and_check(void *ptr, size_t size) {
    void *new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(1);
    }
    return new_ptr;
}

void resize_array(Array *array, int new_size) {
    array->elements = (int*)realloc_and_check(array->elements, new_size * sizeof(int));
    array->size = new_size;
}

int main() {
    srand(time(0));
    Array *array = create_array(ARRAY_SIZE);
    fill_array(array);
    printf("Original array: ");
    print_array(array);

    int new_size = array->size + 5;
    resize_array(array, new_size);
    for (int i = array->size - 5; i < array->size; i++) {
        array->elements[i] = rand() % 100;
    }
    printf("Resized array: ");
    print_array(array);

    free(array->elements);
    free(array);

    return 0;
}