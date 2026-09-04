#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node *array;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (Node*)malloc(size * sizeof(Node));
    arr->size = size;
    return arr;
}

void destroy_array(Array *arr) {
    free(arr->array);
    free(arr);
}

void populate_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i].value = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i].value);
    }
    printf("\n");
}

void selection_sort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->array[j].value < arr->array[min_index].value) {
                min_index = j;
            }
        }
        if (min_index != i) {
            Node temp = arr->array[i];
            arr->array[i] = arr->array[min_index];
            arr->array[min_index] = temp;
        }
    }
}

int main() {
    srand(time(NULL));
    Array *arr = create_array(ARRAY_SIZE);
    populate_array(arr);
    printf("Unsorted array:\n");
    print_array(arr);
    selection_sort(arr);
    printf("Sorted array:\n");
    print_array(arr);
    destroy_array(arr);
    return 0;
}