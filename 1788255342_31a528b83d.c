#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int size;
    int data[MAX_SIZE];
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubble_sort(Array* arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array* arr = create_array(10);
    printf("Original array:\n");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array:\n");
    print_array(arr);
    free(arr);
    return 0;
}