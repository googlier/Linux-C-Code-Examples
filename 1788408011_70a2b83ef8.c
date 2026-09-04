#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initial_size * sizeof(int));
    array->size = initial_size;
    return array;
}

void add_to_array(DynamicArray *array, int value) {
    if (array->size == 0) {
        array->data = (int*)realloc(array->data, sizeof(int));
        array->size = 1;
    } else {
        array->data = (int*)realloc(array->data, (array->size + 1) * sizeof(int));
        array->size += 1;
    }
    array->data[array->size - 1] = value;
}

int binary_search(DynamicArray *array, int target) {
    int left = 0;
    int right = array->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (array->data[mid] == target) {
            return mid;
        } else if (array->data[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    DynamicArray *array = create_dynamic_array(0);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_to_array(array, rand() % 1000);
    }
    qsort(array->data, array->size, sizeof(int), (int (*)(const void *, const void *))strcmp);
    int target = rand() % 1000;
    int result = binary_search(array, target);
    printf("Target %d found at index %d\n", target, result);
    free(array->data);
    free(array);
    return 0;
}