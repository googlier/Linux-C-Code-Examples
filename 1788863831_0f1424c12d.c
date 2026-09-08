#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *arr;
    int size;
} Array;

Array* create_array(int size) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->arr = (int*)malloc(size * sizeof(int));
    array->size = size;
    for(int i = 0; i < size; i++) {
        array->arr[i] = rand() % 100;
    }
    return array;
}

void destroy_array(Array *array) {
    free(array->arr);
    free(array);
}

void print_array(Array *array) {
    for(int i = 0; i < array->size; i++) {
        printf("%d ", array->arr[i]);
    }
    printf("\n");
}

void bubble_sort(Array *array) {
    for(int i = 0; i < array->size - 1; i++) {
        for(int j = 0; j < array->size - i - 1; j++) {
            if(array->arr[j] > array->arr[j + 1]) {
                int temp = array->arr[j];
                array->arr[j] = array->arr[j + 1];
                array->arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int size = 10;
    Array *array = create_array(size);
    printf("Original array:\n");
    print_array(array);
    bubble_sort(array);
    printf("Sorted array:\n");
    print_array(array);
    destroy_array(array);
    return 0;
}