#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int* generate_random_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX;
    }
    return array;
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void insertion_sort(int* array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    int size = 10;
    int* array = generate_random_array(size);
    printf("Original array: ");
    print_array(array, size);
    insertion_sort(array, size);
    printf("Sorted array: ");
    print_array(array, size);
    free(array);
    return 0;
}