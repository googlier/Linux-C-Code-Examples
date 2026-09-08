#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* allocator(int size) {
    return malloc(size);
}

void deallocator(void* ptr) {
    free(ptr);
}

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* create_array(int size) {
    DynamicArray* array = (DynamicArray*)allocator(sizeof(DynamicArray));
    array->data = (int*)allocator(size * sizeof(int));
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
    return array;
}

void print_array(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroy_array(DynamicArray* array) {
    deallocator(array->data);
    deallocator(array);
}

int main() {
    srand(time(NULL));
    DynamicArray* array = create_array(ARRAY_SIZE);
    printf("Original array: ");
    print_array(array);
    destroy_array(array);
    return 0;
}