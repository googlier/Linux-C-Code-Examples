#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int* generate_random_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void selection_sort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            int temp = array[i];
            array[i] = array[min_index];
            array[min_index] = temp;
        }
    }
}

int main() {
    int* array = generate_random_array(ARRAY_SIZE);
    printf("Original array: ");
    print_array(array, ARRAY_SIZE);
    selection_sort(array, ARRAY_SIZE);
    printf("Sorted array: ");
    print_array(array, ARRAY_SIZE);
    free(array);
    return 0;
}