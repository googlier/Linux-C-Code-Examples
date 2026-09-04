#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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

int* bubble_sort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    return array;
}

int main() {
    int size = 20;
    int* array = generate_random_array(size);
    printf("Original array: \n");
    print_array(array, size);
    int* sorted_array = bubble_sort(array, size);
    printf("Sorted array: \n");
    print_array(sorted_array, size);
    free(array);
    free(sorted_array);
    return 0;
}