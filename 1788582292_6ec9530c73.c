#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *array;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*) malloc(sizeof(Array));
    arr->array = (int*) malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    srand(time(NULL));
    for(int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void reverse_array(Array *arr) {
    for(int i = 0; i < arr->size / 2; i++) {
        int temp = arr->array[i];
        arr->array[i] = arr->array[arr->size - i - 1];
        arr->array[arr->size - i - 1] = temp;
    }
}

int main() {
    Array *arr = create_array(10);
    fill_array(arr);
    printf("Original array: ");
    print_array(arr);
    reverse_array(arr);
    printf("Reversed array: ");
    print_array(arr);
    free(arr->array);
    free(arr);
    return 0;
}