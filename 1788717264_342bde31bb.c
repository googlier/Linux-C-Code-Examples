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
    for(int i = 0; i < size; i++) {
        array->elements[i] = rand() % 100;
    }
    return array;
}

void print_array(Array *array) {
    for(int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

void bubble_sort(Array *array) {
    int temp;
    for(int i = 0; i < array->size; i++) {
        for(int j = 0; j < array->size - i - 1; j++) {
            if(array->elements[j] > array->elements[j + 1]) {
                temp = array->elements[j];
                array->elements[j] = array->elements[j + 1];
                array->elements[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *array = create_array(SIZE);
    printf("Original array: ");
    print_array(array);
    bubble_sort(array);
    printf("Sorted array: ");
    print_array(array);
    free(array->elements);
    free(array);
    return 0;
}