#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->elements = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fill_array(Array *array) {
    for(int i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for(int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

void sort_array(Array *array) {
    for(int i = 0; i < array->size-1; i++) {
        for(int j = i+1; j < array->size; j++) {
            if(array->elements[i] > array->elements[j]) {
                int temp = array->elements[i];
                array->elements[i] = array->elements[j];
                array->elements[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *array = create_array(SIZE);
    fill_array(array);
    printf("Original array:\n");
    print_array(array);
    sort_array(array);
    printf("Sorted array:\n");
    print_array(array);
    free(array->elements);
    free(array);
    return 0;
}