#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *array;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % 100;
    }
    return arr;
}

void display_array(Array *arr) {
    printf("Array elements: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void delete_array(Array *arr) {
    free(arr->array);
    free(arr);
}

Array* copy_array(Array *arr) {
    Array *new_arr = (Array*)malloc(sizeof(Array));
    new_arr->array = (int*)malloc(arr->size * sizeof(int));
    new_arr->size = arr->size;
    for (int i = 0; i < arr->size; i++) {
        new_arr->array[i] = arr->array[i];
    }
    return new_arr;
}

int main() {
    srand(time(NULL));
    Array *original_array = create_array(ARRAY_SIZE);
    display_array(original_array);
    Array *copied_array = copy_array(original_array);
    display_array(copied_array);
    delete_array(original_array);
    delete_array(copied_array);
    return 0;
}