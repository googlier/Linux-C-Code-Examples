#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

int* generate_random_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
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
    srand(time(0));
    int* array = generate_random_array(MAX_SIZE);
    printf("Original array: ");
    print_array(array, MAX_SIZE);
    bubble_sort(array, MAX_SIZE);
    printf("Sorted array: ");
    print_array(array, MAX_SIZE);
    free(array);
    return 0;
}