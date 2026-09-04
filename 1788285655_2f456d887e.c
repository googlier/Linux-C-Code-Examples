#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void init_array(Array *arr) {
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

int get_random_element(Array *arr) {
    return arr->data[rand() % arr->size];
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array myArray;
    init_array(&myArray);
    printf("Random element: %d\n", get_random_element(&myArray));
    printf("Array: ");
    print_array(&myArray);
    return 0;
}