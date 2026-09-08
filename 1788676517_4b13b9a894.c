#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int size;
    int* elements;
} Array;

Array create_array(int size) {
    Array arr;
    arr.size = size;
    arr.elements = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr.elements[i] = rand() % 1000;
    }
    return arr;
}

void destroy_array(Array* arr) {
    free(arr->elements);
}

void bubble_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array arr = create_array(ARRAY_SIZE);
    bubble_sort(arr.elements, arr.size);
    print_array(arr.elements, arr.size);
    destroy_array(&arr);
    return 0;
}