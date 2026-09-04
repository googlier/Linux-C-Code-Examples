#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* array;
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int find_max(Array* arr) {
    int max = arr->array[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->array[i] > max) {
            max = arr->array[i];
        }
    }
    return max;
}

void free_array(Array* arr) {
    free(arr->array);
    free(arr);
}

int main() {
    srand(time(0));
    Array* arr = create_array(10);
    fill_array(arr);
    print_array(arr);
    int max = find_max(arr);
    printf("Max: %d\n", max);
    free_array(arr);
    return 0;
}