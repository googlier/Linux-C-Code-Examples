#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

int* generate_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX_VALUE;
    }
    return array;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int size = 10;
    int* array = generate_array(size);
    printf("Original array:\n");
    print_array(array, size);
    bubble_sort(array, size);
    printf("Sorted array:\n");
    print_array(array, size);
    free(array);
    return 0;
}