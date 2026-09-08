#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

typedef struct {
    Array *array;
    int (*get)(Array *, int);
} ArrayAdapter;

int get_element(Array *array, int index) {
    if (index < 0 || index >= array->size) {
        return -1;
    }
    return array->elements[index];
}

void populate_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 100;
    }
}

void display_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array array = {malloc(sizeof(int) * ARRAY_SIZE), ARRAY_SIZE};
    populate_array(&array);
    display_array(&array);

    ArrayAdapter adapter = {&array, get_element};
    printf("Element at index 5: %d\n", adapter.get(&adapter, 5));

    free(array.elements);
    return 0;
}