#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int size;
    int data[ARRAY_SIZE];
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

Iterator *create_iterator(Array *array) {
    Iterator *it = (Iterator *)malloc(sizeof(Iterator));
    it->array = array;
    it->index = 0;
    return it;
}

int iterator_has_next(Iterator *it) {
    return it->index < it->array->size;
}

int iterator_next(Iterator *it) {
    if (iterator_has_next(it)) {
        return it->array->data[it->index++];
    }
    return -1;
}

void free_iterator(Iterator *it) {
    free(it);
}

void fill_array(Array *array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
    array->size = ARRAY_SIZE;
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array array;
    fill_array(&array);
    print_array(&array);

    Iterator *it = create_iterator(&array);
    while (iterator_has_next(it)) {
        printf("Next element: %d\n", iterator_next(it));
    }
    free_iterator(it);

    return 0;
}