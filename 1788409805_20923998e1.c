#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *array = (Array *)malloc(sizeof(Array));
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fill_array_with_random(Array *array) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *array) {
    free(array->data);
    free(array);
}

int main() {
    Array *array = create_array(ARRAY_SIZE);
    fill_array_with_random(array);
    printf("Original array:\n");
    print_array(array);
    destroy_array(array);
    return 0;
}