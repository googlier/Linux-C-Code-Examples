#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int array[ARRAY_SIZE];
} Array;

void fill_array(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->array[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

void bubble_sort(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = 0; j < ARRAY_SIZE - 1 - i; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array myArray;
    fill_array(&myArray);
    print_array(&myArray);
    bubble_sort(&myArray);
    print_array(&myArray);
    return 0;
}