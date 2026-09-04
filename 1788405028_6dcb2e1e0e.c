#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* create_array(int size) {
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
    srand(time(0));
    int* array = create_array(SIZE);
    printf("Original array: ");
    print_array(array, SIZE);
    array = bubble_sort(array, SIZE);
    printf("Sorted array: ");
    print_array(array, SIZE);
    free(array);
    return 0;
}