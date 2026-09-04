#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.array = (int *)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void fill_array(Array arr, int min, int max) {
    srand(time(0));
    for (int i = 0; i < arr.size; i++) {
        arr.array[i] = min + rand() % (max - min + 1);
    }
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.array[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array arr) {
    for (int i = 0; i < arr.size - 1; i++) {
        for (int j = 0; j < arr.size - i - 1; j++) {
            if (arr.array[j] > arr.array[j + 1]) {
                swap(&arr.array[j], &arr.array[j + 1]);
            }
        }
    }
}

int main() {
    Array arr = create_array(SIZE);
    fill_array(arr, 1, 100);
    printf("Original array: ");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted array: ");
    print_array(arr);
    free(arr.array);
    return 0;
}