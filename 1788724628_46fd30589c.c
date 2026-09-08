#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

Array* create_array() {
    Array* arr = (Array*)malloc(sizeof(Array));
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void sort_array(Array* arr) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array* arr = create_array();
    printf("Original Array: ");
    print_array(arr);
    sort_array(arr);
    printf("Sorted Array: ");
    print_array(arr);
    free(arr);
    return 0;
}