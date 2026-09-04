#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void fill_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void reverse_array(Array *arr) {
    int start = 0;
    int end = SIZE - 1;
    while (start < end) {
        int temp = arr->data[start];
        arr->data[start] = arr->data[end];
        arr->data[end] = temp;
        start++;
        end--;
    }
}

int main() {
    Array arr;
    fill_array(&arr);
    printf("Original array: ");
    print_array(&arr);
    reverse_array(&arr);
    printf("Reversed array: ");
    print_array(&arr);
    return 0;
}