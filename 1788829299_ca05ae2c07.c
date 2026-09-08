#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initialize_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        arr->data[i] = rand() % 100;
    }
    arr->size = ARRAY_SIZE;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; ++i) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void reverse_array(Array *arr) {
    int start = 0;
    int end = arr->size - 1;
    while (start < end) {
        int temp = arr->data[start];
        arr->data[start] = arr->data[end];
        arr->data[end] = temp;
        start++;
        end--;
    }
}

int main() {
    Array myArray;
    initialize_array(&myArray);
    printf("Original array: ");
    print_array(&myArray);
    reverse_array(&myArray);
    printf("Reversed array: ");
    print_array(&myArray);
    return 0;
}