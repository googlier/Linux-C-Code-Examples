#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

typedef struct {
    Array *array;
    int size;
} ArrayWrapper;

ArrayWrapper *create_array_wrapper() {
    ArrayWrapper *wrapper = (ArrayWrapper *)malloc(sizeof(ArrayWrapper));
    wrapper->array = (Array *)malloc(sizeof(Array));
    wrapper->size = ARRAY_SIZE;
    return wrapper;
}

void fill_array_with_random_numbers(ArrayWrapper *wrapper) {
    for (int i = 0; i < wrapper->size; i++) {
        wrapper->array->data[i] = rand() % 100;
    }
}

void print_array(ArrayWrapper *wrapper) {
    for (int i = 0; i < wrapper->size; i++) {
        printf("%d ", wrapper->array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    ArrayWrapper *wrapper = create_array_wrapper();
    fill_array_with_random_numbers(wrapper);
    printf("Random numbers: ");
    print_array(wrapper);
    free(wrapper->array);
    free(wrapper);
    return 0;
}