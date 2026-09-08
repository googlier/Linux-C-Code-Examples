#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroy_dynamic_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

void insert_at_index(DynamicArray *arr, int index, int value) {
    if (index >= arr->size) {
        arr->data = (int*)realloc(arr->data, (arr->size * 2) * sizeof(int));
        arr->size *= 2;
    }
    arr->data[index] = value;
}

int get_value(DynamicArray *arr, int index) {
    return arr->data[index];
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = create_dynamic_array(ARRAY_SIZE);
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert_at_index(arr, i, rand() % 100);
    }
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", get_value(arr, i));
    }
    printf("\n");
    
    destroy_dynamic_array(arr);
    return 0;
}