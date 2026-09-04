#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_array(Array* arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    Array* arr = create_array(size);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    destroy_array(arr);
    return 0;
}