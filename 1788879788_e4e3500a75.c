#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
}

void bubble_sort(void* array, int size) {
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

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = 10;
    void* array = create_array(size);
    fill_array(array, size);
    printf("Original array: ");
    print_array(array, size);
    bubble_sort(array, size);
    printf("Sorted array: ");
    print_array(array, size);
    free(array);
    return 0;
}