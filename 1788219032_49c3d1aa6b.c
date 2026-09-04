#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* create_array() {
    int* array = (int*)malloc(SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return array;
}

void fill_array(int* array) {
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void print_array(int* array) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int* array = create_array();
    fill_array(array);
    printf("Original array: ");
    print_array(array);
    // Apply Bubble Sort
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    printf("Sorted array: ");
    print_array(array);
    free(array);
    return 0;
}