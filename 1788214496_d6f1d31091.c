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

void populate_array(Array *array) {
    for(int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for(int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubble_sort(Array *array) {
    for(int i = 0; i < array->size - 1; i++) {
        for(int j = 0; j < array->size - i - 1; j++) {
            if(array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *array = create_array(ARRAY_SIZE);
    populate_array(array);
    printf("Original Array: ");
    print_array(array);
    bubble_sort(array);
    printf("Sorted Array: ");
    print_array(array);
    free(array->data);
    free(array);
    return 0;
}