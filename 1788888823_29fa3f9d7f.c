#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void initialize_array(Array *arr) {
    arr->length = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubble_sort(Array *arr) {
    for (int i = 0; i < arr->length - 1; i++) {
        for (int j = 0; j < arr->length - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array arr;
    initialize_array(&arr);
    printf("Original array: ");
    print_array(&arr);
    bubble_sort(&arr);
    printf("Sorted array: ");
    print_array(&arr);
    return 0;
}