#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray *create_array(int size) {
    DynamicArray *arr = (DynamicArray *)malloc(sizeof(DynamicArray));
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void add_element(DynamicArray *arr, int element) {
    if (arr->size == 0) {
        arr->data[0] = element;
        arr->size = 1;
    } else {
        arr->data = (int *)realloc(arr->data, (arr->size + 1) * sizeof(int));
        arr->data[arr->size++] = element;
    }
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = create_array(SIZE);
    for (int i = 0; i < SIZE; i++) {
        int random_number = rand() % 100;
        add_element(arr, random_number);
    }
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
    free(arr->data);
    free(arr);
    return 0;
}