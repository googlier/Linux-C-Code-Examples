#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element elements[ARRAY_SIZE];
    int count;
} Array;

Array* create_array() {
    Array* array = (Array*)malloc(sizeof(Array));
    array->count = 0;
    return array;
}

void add_element(Array* array, int value) {
    if (array->count < ARRAY_SIZE) {
        array->elements[array->count].value = value;
        array->count++;
    }
}

void display_array(Array* array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->elements[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array* array = create_array();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(array, rand() % 100);
    }
    display_array(array);
    free(array);
    return 0;
}