#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

Array* create_array() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = 0;
    return arr;
}

void add_to_array(Array* arr, int value) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void shuffle_array(Array* arr) {
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    Array* arr = create_array();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_to_array(arr, i + 1);
    }
    printf("Original Array: ");
    print_array(arr);
    shuffle_array(arr);
    printf("Shuffled Array: ");
    print_array(arr);
    free(arr);
    return 0;
}