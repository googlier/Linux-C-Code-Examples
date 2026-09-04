#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.data = (int*)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void destroy_array(Array arr) {
    free(arr.data);
}

void fill_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        arr.data[i] = rand() % 100;
    }
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void bubble_sort(Array arr) {
    int temp;
    for (int i = 0; i < arr.size - 1; i++) {
        for (int j = 0; j < arr.size - i - 1; j++) {
            if (arr.data[j] > arr.data[j + 1]) {
                temp = arr.data[j];
                arr.data[j] = arr.data[j + 1];
                arr.data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Array arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Original Array:\n");
    print_array(arr);
    bubble_sort(arr);
    printf("Sorted Array:\n");
    print_array(arr);
    destroy_array(arr);
    return 0;
}