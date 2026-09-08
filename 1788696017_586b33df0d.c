#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int size;
    int *array;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->array = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        arr->array[i] = rand() % MAX;
    }
    return arr;
}

void destroy_array(Array *arr) {
    free(arr->array);
    free(arr);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(Array *arr) {
    for(int i = 0; i < arr->size - 1; i++) {
        for(int j = 0; j < arr->size - i - 1; j++) {
            if(arr->array[j] > arr->array[j + 1]) {
                swap(&arr->array[j], &arr->array[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array(10);
    bubble_sort(arr);
    printf("Sorted array: ");
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
    destroy_array(arr);
    return 0;
}