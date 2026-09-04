#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int size) {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroy_dynamic_array(DynamicArray* array) {
    free(array->data);
    free(array);
}

void add_element(DynamicArray* array, int element) {
    array->data = realloc(array->data, (array->size + 1) * sizeof(int));
    array->data[array->size] = element;
    array->size++;
}

void shuffle_array(DynamicArray* array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int main() {
    DynamicArray* array = create_dynamic_array(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, i + 1);
    }
    shuffle_array(array);
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
    destroy_dynamic_array(array);
    return 0;
}