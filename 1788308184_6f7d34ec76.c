#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initialize_array(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    arr->size = ARRAY_SIZE;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* sort_array(Array *arr) {
    Array *sorted_arr = (Array*)malloc(sizeof(Array));
    for (int i = 0; i < arr->size; i++) {
        sorted_arr->data[i] = arr->data[i];
    }
    sorted_arr->size = arr->size;
    
    for (int i = 0; i < sorted_arr->size - 1; i++) {
        for (int j = i + 1; j < sorted_arr->size; j++) {
            if (sorted_arr->data[i] > sorted_arr->data[j]) {
                int temp = sorted_arr->data[i];
                sorted_arr->data[i] = sorted_arr->data[j];
                sorted_arr->data[j] = temp;
            }
        }
    }
    
    return sorted_arr;
}

int main() {
    srand(time(0));
    Array arr;
    initialize_array(&arr);
    print_array(&arr);
    Array *sorted_arr = sort_array(&arr);
    print_array(sorted_arr);
    free(sorted_arr);
    return 0;
}