#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* create_array(int initial_size) {
    DynamicArray *arr = (DynamicArray*) malloc(sizeof(DynamicArray));
    arr->data = (int*) malloc(initial_size * sizeof(int));
    arr->size = initial_size;
    return arr;
}

void add_element(DynamicArray *arr, int element) {
    arr->data = (int*) realloc(arr->data, (arr->size + 1) * sizeof(int));
    arr->data[arr->size++] = element;
}

void sort_array(DynamicArray *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->data[i] > arr->data[j]) {
                int temp = arr->data[i];
                arr->data[i] = arr->data[j];
                arr->data[j] = temp;
            }
        }
    }
}

void print_array(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = create_array(5);
    for (int i = 0; i < 5; i++) {
        add_element(arr, rand() % 100);
    }
    sort_array(arr);
    print_array(arr);
    free(arr->data);
    free(arr);
    return 0;
}