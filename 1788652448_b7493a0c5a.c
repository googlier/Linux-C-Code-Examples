#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *elements;
    int count;
} DynamicArray;

DynamicArray *create_dynamic_array(int initial_size) {
    DynamicArray *array = (DynamicArray *)malloc(sizeof(DynamicArray));
    array->elements = (int *)malloc(initial_size * sizeof(int));
    array->count = 0;
    return array;
}

void add_element(DynamicArray *array, int element) {
    if (array->count == ARRAY_SIZE) {
        array->elements = (int *)realloc(array->elements, (array->count + 1) * sizeof(int));
    }
    array->elements[array->count++] = element;
}

int binary_search(DynamicArray *array, int target) {
    int left = 0, right = array->count - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (array->elements[mid] == target)
            return mid;
        else if (array->elements[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    DynamicArray *array = create_dynamic_array(10);
    for (int i = 0; i < 10; i++) {
        add_element(array, rand() % 100);
    }
    printf("Random array: ");
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
    int target = rand() % 100;
    printf("Target: %d\n", target);
    int index = binary_search(array, target);
    if (index != -1) {
        printf("Element found at index: %d\n", index);
    } else {
        printf("Element not found\n");
    }
    free(array->elements);
    free(array);
    return 0;
}