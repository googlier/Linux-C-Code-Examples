#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.data = (int *)malloc(size * sizeof(int));
    arr.size = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr.data[i] = rand() % MAX_NUM;
    }
    return arr;
}

void print_array(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

void bubble_sort(Array *arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    int size = 10;
    Array arr = create_array(size);
    printf("Original array:\n");
    print_array(arr);
    bubble_sort(&arr);
    printf("Sorted array:\n");
    print_array(arr);
    free(arr.data);
    return 0;
}