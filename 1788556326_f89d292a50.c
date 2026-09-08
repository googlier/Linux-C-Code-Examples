#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

Array* create_array() {
    Array* array = (Array*)malloc(sizeof(Array));
    if (array == NULL) {
        return NULL;
    }
    array->size = 0;
    return array;
}

void add_element(Array* array, int element) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = element;
    }
}

void shuffle_array(Array* array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

void print_array(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    Array* array = create_array();
    if (array == NULL) {
        return 1;
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, i);
    }

    shuffle_array(array);

    print_array(array);

    free(array);
    return 0;
}