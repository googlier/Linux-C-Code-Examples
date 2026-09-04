#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

Array* create_array() {
    Array* array = (Array*)malloc(sizeof(Array));
    array->size = 0;
    return array;
}

void add_element(Array* array, int element) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = element;
    }
}

int remove_element(Array* array, int element) {
    for (int i = 0; i < array->size; i++) {
        if (array->data[i] == element) {
            for (int j = i; j < array->size - 1; j++) {
                array->data[j] = array->data[j + 1];
            }
            array->size--;
            return 1;
        }
    }
    return 0;
}

void display_array(Array* array) {
    printf("Array: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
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
    
    remove_element(array, rand() % 100);
    
    display_array(array);
    
    free(array);
    
    return 0;
}