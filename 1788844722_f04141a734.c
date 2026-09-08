#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* allocate_memory(size_t size) {
    return malloc(size);
}

void deallocate_memory(void* ptr) {
    free(ptr);
}

void fill_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int* clone_array(int* original, int size) {
    int* clone = allocate_memory(sizeof(int) * size);
    for (int i = 0; i < size; i++) {
        clone[i] = original[i];
    }
    return clone;
}

int main() {
    srand(time(0));
    int* original = allocate_memory(sizeof(int) * ARRAY_SIZE);
    fill_array(original, ARRAY_SIZE);
    print_array(original, ARRAY_SIZE);
    int* clone = clone_array(original, ARRAY_SIZE);
    print_array(clone, ARRAY_SIZE);
    deallocate_memory(original);
    deallocate_memory(clone);
    return 0;
}