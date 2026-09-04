#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int* create_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return array;
}

void fill_array(int* array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void bubble_sort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    int* array = create_array(SIZE);
    fill_array(array, SIZE);
    printf("Original array: ");
    print_array(array, SIZE);
    bubble_sort(array, SIZE);
    printf("Sorted array: ");
    print_array(array, SIZE);
    free(array);
    return 0;
}