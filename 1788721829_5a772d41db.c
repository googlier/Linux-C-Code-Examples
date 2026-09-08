#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* create_dynamic_array() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->nodes = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    array->size = 0;
    array->capacity = ARRAY_SIZE;
    return array;
}

void resize_dynamic_array(DynamicArray* array) {
    array->capacity *= 2;
    Node* new_nodes = (Node*)realloc(array->nodes, array->capacity * sizeof(Node));
    array->nodes = new_nodes;
}

void add_to_array(DynamicArray* array, int value) {
    if (array->size == array->capacity) {
        resize_dynamic_array(array);
    }
    array->nodes[array->size].data = value;
    array->size++;
}

void print_array(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->nodes[i].data);
    }
    printf("\n");
}

void destroy_dynamic_array(DynamicArray* array) {
    free(array->nodes);
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray* array = create_dynamic_array();

    for (int i = 0; i < 20; i++) {
        add_to_array(array, rand() % 100);
    }

    print_array(array);

    destroy_dynamic_array(array);

    return 0;
}