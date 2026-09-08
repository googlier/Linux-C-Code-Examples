#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.data = (int *)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void fill_array(Array *arr, int min, int max) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = min + rand() % (max - min + 1);
    }
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void bubble_sort(Array *arr) {
    int swapped;
    for (int i = 0; i < arr->size - 1; i++) {
        swapped = 0;
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    Array arr = create_array(10);
    fill_array(&arr, 1, 100);
    printf("Original array: ");
    print_array(arr);
    bubble_sort(&arr);
    printf("Sorted array: ");
    print_array(arr);
    free(arr.data);
    return 0;
}