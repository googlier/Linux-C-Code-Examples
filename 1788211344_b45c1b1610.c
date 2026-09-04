#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*) malloc(sizeof(Array));
    arr->elements = (int*) malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void populate_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % MAX;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

void sort_array(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->elements[j] > arr->elements[j + 1]) {
                int temp = arr->elements[j];
                arr->elements[j] = arr->elements[j + 1];
                arr->elements[j + 1] = temp;
            }
        }
    }
}

int main() {
    int size = 10;
    Array *arr = create_array(size);
    populate_array(arr);
    print_array(arr);
    sort_array(arr);
    print_array(arr);
    free(arr->elements);
    free(arr);
    return 0;
}