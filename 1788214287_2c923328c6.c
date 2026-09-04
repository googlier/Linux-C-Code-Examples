#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray *arr = (DynamicArray*) malloc(sizeof(DynamicArray));
    arr->array = (int*) malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroy_dynamic_array(DynamicArray *arr) {
    free(arr->array);
    free(arr);
}

void add_element(DynamicArray *arr, int element) {
    arr->array[arr->size++] = element;
}

void shuffle_array(DynamicArray *arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->array[i];
        arr->array[i] = arr->array[j];
        arr->array[j] = temp;
    }
}

int main() {
    DynamicArray *arr = create_dynamic_array(MAX);
    for (int i = 0; i < MAX; i++) {
        add_element(arr, i + 1);
    }
    shuffle_array(arr);
    for (int i = 0; i < MAX; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
    destroy_dynamic_array(arr);
    return 0;
}