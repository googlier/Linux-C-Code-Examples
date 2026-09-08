#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int size;
    int *data;
} Array;

Array* create_array(int size) {
    Array *arr = malloc(sizeof(Array));
    arr->size = size;
    arr->data = malloc(size * sizeof(int));
    return arr;
}

void fill_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int find_max(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    Array *arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Array: ");
    print_array(arr);
    printf("Max value: %d\n", find_max(arr));
    free(arr->data);
    free(arr);
    return 0;
}