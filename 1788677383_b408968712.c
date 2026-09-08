#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.size = size;
    arr.data = (int *)malloc(size * sizeof(int));
    return arr;
}

void destroy_array(Array arr) {
    free(arr.data);
}

void populate_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        arr.data[i] = rand() % 100;
    }
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void bubble_sort(Array arr) {
    for (int i = 0; i < arr.size - 1; i++) {
        for (int j = 0; j < arr.size - i - 1; j++) {
            if (arr.data[j] > arr.data[j + 1]) {
                int temp = arr.data[j];
                arr.data[j] = arr.data[j + 1];
                arr.data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array arr = create_array(SIZE);
    populate_array(arr);
    printf("Original array:\n");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array:\n");
    print_array(arr);
    destroy_array(arr);
    return 0;
}