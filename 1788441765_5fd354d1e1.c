#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create_array(int size) {
    int* arr = malloc(size * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return arr;
}

void fill_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void* apply_strategy(void* (*strategy)(int*, int), int* arr, int size) {
    return strategy(arr, size);
}

int* sort_array(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr;
}

int* filter_array(int* arr, int size) {
    int* filtered = create_array(size);
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            filtered[count++] = arr[i];
        }
    }
    return filtered;
}

int main() {
    srand(time(NULL));
    int* arr = create_array(SIZE);
    fill_array(arr, SIZE);
    printf("Original array: ");
    print_array(arr, SIZE);

    int* sorted_arr = apply_strategy(sort_array, arr, SIZE);
    printf("Sorted array: ");
    print_array(sorted_arr, SIZE);

    int* filtered_arr = apply_strategy(filter_array, arr, SIZE);
    printf("Filtered array: ");
    print_array(filtered_arr, SIZE);

    free(arr);
    free(sorted_arr);
    free(filtered_arr);
    return 0;
}