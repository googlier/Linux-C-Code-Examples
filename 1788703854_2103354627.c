#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int size;
    int data[ARRAY_SIZE];
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_size) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = initial_size;
    return array;
}

void add_element(DynamicArray* array, int element) {
    if (array->size >= ARRAY_SIZE) {
        printf("Array is full!\n");
        return;
    }
    array->data[array->size++] = element;
}

void print_array(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray* myArray = create_dynamic_array(5);

    for (int i = 0; i < 10; i++) {
        add_element(myArray, rand() % 100);
    }

    print_array(myArray);

    free(myArray);
    return 0;
}