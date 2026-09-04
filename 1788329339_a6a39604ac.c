#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void populate_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void* sort_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return array;
}

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    void* array = create_array(SIZE);
    populate_array(array, SIZE);
    printf("Original array: ");
    print_array(array, SIZE);
    array = sort_array(array, SIZE);
    printf("Sorted array: ");
    print_array(array, SIZE);
    free(array);
    return 0;
}