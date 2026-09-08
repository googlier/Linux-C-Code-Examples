#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

Array* create_array() {
    Array* array = (Array*)malloc(sizeof(Array));
    array->size = 0;
    return array;
}

void insert_element(Array* array, int value) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = value;
    } else {
        printf("Array is full\n");
    }
}

void print_array(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubble_sort(Array* array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array* array = create_array();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert_element(array, rand() % 100);
    }
    printf("Original array: ");
    print_array(array);
    bubble_sort(array);
    printf("Sorted array: ");
    print_array(array);
    free(array);
    return 0;
}