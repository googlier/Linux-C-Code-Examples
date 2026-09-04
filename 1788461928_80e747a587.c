#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int length;
} Array;

Array* create_array(int size) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->data = (int*)malloc(size * sizeof(int));
    array->length = size;
    return array;
}

void fill_array(Array *array) {
    for (int i = 0; i < array->length; i++) {
        array->data[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->length; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(0));
    Array *array = create_array(ARRAY_SIZE);
    fill_array(array);
    print_array(array);
    destroy_array(array);
    return 0;
}