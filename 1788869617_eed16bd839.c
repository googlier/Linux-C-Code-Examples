#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

Array* create_array() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = 0;
    return arr;
}

void add_element(Array* arr, int element) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = element;
    }
}

void shuffle_array(Array* arr) {
    srand(time(0));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array* arr = create_array();
    for (int i = 0; i < 10; i++) {
        add_element(arr, i + 1);
    }
    printf("Original array:\n");
    print_array(arr);
    shuffle_array(arr);
    printf("Shuffled array:\n");
    print_array(arr);
    free(arr);
    return 0;
}