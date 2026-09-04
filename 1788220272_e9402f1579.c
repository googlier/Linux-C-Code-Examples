#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void free_dynamic_array(DynamicArray* array) {
    free(array->data);
    free(array);
}

void populate_array(DynamicArray* array, int min, int max) {
    for (int i = 0; i < array->size; i++) {
        array->data[i] = min + rand() % (max - min + 1);
    }
}

void print_array(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    DynamicArray* array = create_dynamic_array(ARRAY_SIZE);
    populate_array(array, 1, 1000);
    printf("Original Array:\n");
    print_array(array);

    // Bubble Sort Implementation
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - 1 - i; j++) {
            if (array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }

    printf("Sorted Array:\n");
    print_array(array);

    free_dynamic_array(array);

    return 0;
}