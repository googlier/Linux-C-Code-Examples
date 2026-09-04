#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = 0;
    return array;
}

void add_element(DynamicArray* array, int element) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = element;
    }
}

void sort_array(DynamicArray* array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    DynamicArray* array = create_dynamic_array();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, rand() % 100);
    }

    printf("Original array:\n");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    sort_array(array);

    printf("Sorted array:\n");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    free(array);
    return 0;
}