#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = 0;
    return array;
}

void add_element(DynamicArray* array, int element) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = element;
    } else {
        printf("Array is full!\n");
    }
}

void print_array(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroy_dynamic_array(DynamicArray* array) {
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray* array = create_dynamic_array();
    
    for (int i = 0; i < 15; i++) {
        add_element(array, rand() % 100);
    }
    
    print_array(array);
    
    destroy_dynamic_array(array);
    
    return 0;
}