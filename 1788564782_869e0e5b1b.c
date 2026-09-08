#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    Array *arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Original Array:\n");
    print_array(arr);

    // Using Singleton design pattern to ensure only one instance of the ArrayPrinter exists
    static ArrayPrinter *printer = NULL;

    if (printer == NULL) {
        printer = (ArrayPrinter*)malloc(sizeof(ArrayPrinter));
        printer->print = print_array;
    }

    printf("Printing using Singleton:\n");
    printer->print(arr);

    destroy_array(arr);
    free(printer);

    return 0;
}