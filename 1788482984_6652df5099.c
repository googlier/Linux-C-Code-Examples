#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

Array* create_array() {
    Array* arr = (Array*)malloc(sizeof(Array));
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array* arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void insertion_sort(Array* arr) {
    int i, key, j;
    for (i = 1; i < SIZE; i++) {
        key = arr->data[i];
        j = i - 1;
        while (j >= 0 && arr->data[j] > key) {
            arr->data[j + 1] = arr->data[j];
            j = j - 1;
        }
        arr->data[j + 1] = key;
    }
}

int main() {
    Array* arr = create_array();
    printf("Original array: ");
    print_array(arr);
    insertion_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    free(arr);
    return 0;
}