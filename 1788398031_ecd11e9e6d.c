#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void init_array(Array *arr) {
    arr->count = 0;
}

void add_element(Array *arr, int value) {
    if (arr->count < ARRAY_SIZE) {
        arr->data[arr->count++] = value;
    } else {
        printf("Array is full\n");
    }
}

int get_element(Array *arr, int index) {
    if (index >= 0 && index < arr->count) {
        return arr->data[index];
    } else {
        printf("Index out of bounds\n");
        return -1;
    }
}

int main() {
    srand(time(0));
    Array my_array;
    init_array(&my_array);

    for (int i = 0; i < 20; i++) {
        add_element(&my_array, rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Element at index %d: %d\n", i, get_element(&my_array, i));
    }

    return 0;
}