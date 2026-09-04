#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

Array *create_array(int size) {
    Array *array = (Array *)malloc(sizeof(Array));
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fill_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *array) {
    free(array->data);
    free(array);
}

void bubble_sort(Array *array) {
    int temp;
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *array = create_array(10);
    fill_array(array);
    printf("Original array: ");
    print_array(array);
    bubble_sort(array);
    printf("Sorted array: ");
    print_array(array);
    destroy_array(array);
    return 0;
}