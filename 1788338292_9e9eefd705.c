#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroy_dynamic_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void populate_array(DynamicArray *arr, int min, int max) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % (max - min + 1) + min;
    }
}

int find_max(DynamicArray *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));

    DynamicArray *arr = create_dynamic_array(ARRAY_SIZE);
    populate_array(arr, 1, 1000);

    int max_value = find_max(arr);

    printf("The maximum value in the array is: %d\n", max_value);

    destroy_dynamic_array(arr);

    return 0;
}