#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *array;
    int size;
} ArrayWrapper;

ArrayWrapper *create_array(int size) {
    ArrayWrapper *wrapper = (ArrayWrapper *)malloc(sizeof(ArrayWrapper));
    wrapper->array = (int *)malloc(size * sizeof(int));
    wrapper->size = size;
    return wrapper;
}

void populate_array(ArrayWrapper *wrapper) {
    srand(time(NULL));
    for (int i = 0; i < wrapper->size; i++) {
        wrapper->array[i] = rand() % 100;
    }
}

void shuffle_array(ArrayWrapper *wrapper) {
    srand(time(NULL));
    for (int i = wrapper->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = wrapper->array[i];
        wrapper->array[i] = wrapper->array[j];
        wrapper->array[j] = temp;
    }
}

int binary_search(ArrayWrapper *wrapper, int target) {
    int left = 0;
    int right = wrapper->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (wrapper->array[mid] == target) {
            return mid;
        } else if (wrapper->array[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

void free_array(ArrayWrapper *wrapper) {
    free(wrapper->array);
    free(wrapper);
}

int main() {
    ArrayWrapper *array = create_array(ARRAY_SIZE);
    populate_array(array);
    shuffle_array(array);

    int target = rand() % 100;
    int result = binary_search(array, target);

    if (result != -1) {
        printf("Element found at index: %d\n", result);
    } else {
        printf("Element not found\n");
    }

    free_array(array);
    return 0;
}