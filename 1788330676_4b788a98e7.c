#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int size;
    int *data;
} Array;

Array *create_array(int size) {
    Array *array = (Array *)malloc(sizeof(Array));
    array->size = size;
    array->data = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % MAX;
    }
    return array;
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array *array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                swap(&array->data[j], &array->data[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *array = create_array(10);
    printf("Original array:\n");
    print_array(array);
    bubble_sort(array);
    printf("Sorted array:\n");
    print_array(array);
    free(array->data);
    free(array);
    return 0;
}