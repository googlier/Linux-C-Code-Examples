#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void fill_array(Array *arr, int min, int max) {
    srand(time(NULL));
    for(int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % (max - min + 1) + min;
    }
}

void print_array(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    Array *arr = create_array(10);
    fill_array(arr, 1, 100);
    printf("Original Array: ");
    print_array(arr);

    // Implementing Singleton Design Pattern
    typedef struct {
        Array *array;
    } Singleton;

    Singleton *singleton = (Singleton*)malloc(sizeof(Singleton));
    singleton->array = arr;

    printf("Singleton Array: ");
    print_array(singleton->array);

    destroy_array(arr);
    free(singleton);

    return 0;
}