#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void populate_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void sort_array(void* array, int size) {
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
}

int main() {
    srand(time(0));
    void* array = create_array(ARRAY_SIZE);
    populate_array(array, ARRAY_SIZE);
    printf("Original Array: ");
    print_array(array, ARRAY_SIZE);
    sort_array(array, ARRAY_SIZE);
    printf("Sorted Array: ");
    print_array(array, ARRAY_SIZE);
    free(array);
    return 0;
}