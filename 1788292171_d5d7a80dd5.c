#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* create_dynamic_array(int initial_size) {
    DynamicArray *da = (DynamicArray*)malloc(sizeof(DynamicArray));
    da->array = (int*)malloc(initial_size * sizeof(int));
    da->size = initial_size;
    return da;
}

void resize_dynamic_array(DynamicArray *da, int new_size) {
    da->array = (int*)realloc(da->array, new_size * sizeof(int));
    da->size = new_size;
}

void add_element(DynamicArray *da, int element) {
    if (da->size == 0) {
        da->size = 1;
        da->array = (int*)malloc(sizeof(int));
    }
    if (da->size == 1 && da->array[0] == 0) {
        da->array[0] = element;
        return;
    }
    if (da->array[da->size - 1] != 0) {
        resize_dynamic_array(da, da->size * 2);
    }
    da->array[da->size - 1] = element;
}

void display_array(DynamicArray *da) {
    for (int i = 0; i < da->size; i++) {
        printf("%d ", da->array[i]);
    }
    printf("\n");
}

void destroy_dynamic_array(DynamicArray *da) {
    free(da->array);
    free(da);
}

int main() {
    srand(time(NULL));
    DynamicArray *da = create_dynamic_array(1);
    for (int i = 0; i < MAX_SIZE; i++) {
        add_element(da, rand() % 100);
    }
    display_array(da);
    destroy_dynamic_array(da);
    return 0;
}