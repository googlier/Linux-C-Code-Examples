#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* array;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.array = (int*)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void fill_array_with_random_numbers(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        arr.array[i] = rand() % 100;
    }
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.array[i]);
    }
    printf("\n");
}

void selection_sort(Array arr) {
    for (int i = 0; i < arr.size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < arr.size; j++) {
            if (arr.array[j] < arr.array[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr.array[min_idx];
        arr.array[min_idx] = arr.array[i];
        arr.array[i] = temp;
    }
}

int main() {
    srand(time(NULL));
    Array arr = create_array(ARRAY_SIZE);
    fill_array_with_random_numbers(arr);
    printf("Original array: ");
    print_array(arr);
    selection_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    free(arr.array);
    return 0;
}