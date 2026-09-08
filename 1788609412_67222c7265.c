#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->data = (int*)malloc(size * sizeof(int));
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

void sort_array(Array *array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = i + 1; j < array->size; j++) {
            if (array->data[i] > array->data[j]) {
                int temp = array->data[i];
                array->data[i] = array->data[j];
                array->data[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array *array = create_array(ARRAY_SIZE);
    fill_array(array);
    printf("Original array:\n");
    print_array(array);
    sort_array(array);
    printf("Sorted array:\n");
    print_array(array);
    free(array->data);
    free(array);
    return 0;
}