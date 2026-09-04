#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} ArrayWrapper;

ArrayWrapper* create_array(int size) {
    ArrayWrapper *wrapper = (ArrayWrapper*)malloc(sizeof(ArrayWrapper));
    wrapper->array = (int*)malloc(size * sizeof(int));
    wrapper->size = size;
    return wrapper;
}

void fill_array(ArrayWrapper *wrapper) {
    srand(time(NULL));
    for (int i = 0; i < wrapper->size; i++) {
        wrapper->array[i] = rand() % 100;
    }
}

void print_array(ArrayWrapper *wrapper) {
    for (int i = 0; i < wrapper->size; i++) {
        printf("%d ", wrapper->array[i]);
    }
    printf("\n");
}

void free_array(ArrayWrapper *wrapper) {
    free(wrapper->array);
    free(wrapper);
}

int main() {
    ArrayWrapper *array = create_array(ARRAY_SIZE);
    fill_array(array);
    print_array(array);
    free_array(array);
    return 0;
}