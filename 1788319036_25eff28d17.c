#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* create_array() {
    int* array = (int*)malloc(SIZE * sizeof(int));
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void print_array(int* array) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void bubble_sort(int* array) {
    int temp;
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int* array = create_array();
    printf("Original array: ");
    print_array(array);
    bubble_sort(array);
    printf("Sorted array: ");
    print_array(array);
    free(array);
    return 0;
}