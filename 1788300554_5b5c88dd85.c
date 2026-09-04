#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr, int min, int max) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % (max - min + 1) + min;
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

void free_array(Array *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(NULL));
    Array *arr = create_array(SIZE);
    fill_array(arr, 1, 100);
    printf("Array: ");
    print_array(arr);
    int max = find_max(arr);
    printf("Max element: %d\n", max);
    free_array(arr);
    return 0;
}