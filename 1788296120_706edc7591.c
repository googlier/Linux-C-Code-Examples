#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *elements;
    int length;
} Array;

Array* create_array(int length) {
    Array *array = (Array*) malloc(sizeof(Array));
    array->elements = (int*) malloc(length * sizeof(int));
    array->length = length;
    return array;
}

void fill_array(Array *array) {
    for (int i = 0; i < array->length; i++) {
        array->elements[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->length; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void quicksort(int *array, int low, int high) {
    if (low < high) {
        int pivot = array[high];
        int i = (low - 1);

        for (int j = low; j <= high - 1; j++) {
            if (array[j] < pivot) {
                i++;
                swap(&array[i], &array[j]);
            }
        }
        swap(&array[i + 1], &array[high]);
        int pi = i + 1;

        quicksort(array, low, pi - 1);
        quicksort(array, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    Array *array = create_array(SIZE);
    fill_array(array);
    printf("Original array: ");
    print_array(array);
    quicksort(array->elements, 0, array->length - 1);
    printf("Sorted array: ");
    print_array(array);
    free(array->elements);
    free(array);
    return 0;
}