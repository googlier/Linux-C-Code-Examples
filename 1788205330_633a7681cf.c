#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

Array* create_array(int initial_size) {
    Array* array = (Array*)malloc(sizeof(Array));
    array->size = initial_size;
    for (int i = 0; i < initial_size; i++) {
        array->data[i] = rand() % 100;
    }
    return array;
}

void print_array(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void insert_element(Array* array, int element) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = element;
    } else {
        printf("Array is full\n");
    }
}

int main() {
    srand(time(0));
    Array* my_array = create_array(5);
    print_array(my_array);

    insert_element(my_array, 100);
    print_array(my_array);

    free(my_array);
    return 0;
}