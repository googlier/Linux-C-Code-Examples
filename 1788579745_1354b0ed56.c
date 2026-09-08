#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fill_array(Array *array, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = min + rand() % (max - min + 1);
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void insert_sort(Array *array) {
    for (int i = 1; i < array->size; i++) {
        int key = array->data[i];
        int j = i - 1;
        while (j >= 0 && array->data[j] > key) {
            array->data[j + 1] = array->data[j];
            j--;
        }
        array->data[j + 1] = key;
    }
}

int main() {
    Array *array = create_array(MAX_SIZE);
    fill_array(array, 1, MAX_SIZE);
    printf("Original array: ");
    print_array(array);
    insert_sort(array);
    printf("Sorted array: ");
    print_array(array);
    free(array->data);
    free(array);
    return 0;
}