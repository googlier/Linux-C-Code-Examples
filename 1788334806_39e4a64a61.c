#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} DynamicArray;

void init(DynamicArray *arr, int size) {
    arr->size = size;
    arr->data = (int *)malloc(size * sizeof(int));
}

void add(DynamicArray *arr, int value) {
    arr->data = (int *)realloc(arr->data, (arr->size + 1) * sizeof(int));
    arr->data[arr->size++] = value;
}

void print(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy(DynamicArray *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
}

int main() {
    srand(time(NULL));
    DynamicArray arr;
    init(&arr, 5);
    for (int i = 0; i < 5; i++) {
        add(&arr, rand() % 100);
    }
    print(&arr);
    destroy(&arr);
    return 0;
}