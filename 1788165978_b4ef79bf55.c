#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *data;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
    return arr;
}

void delete_array(Array *arr) {
    free(arr->data);
    free(arr);
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void bubble_sort(Array *arr) {
    int i, j;
    for (i = 0; i < arr->size-1; i++) {
        for (j = 0; j < arr->size-i-1; j++) {
            if (arr->data[j] > arr->data[j+1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j+1];
                arr->data[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array *arr = create_array(10);
    print_array(arr);
    bubble_sort(arr);
    print_array(arr);
    delete_array(arr);
    return 0;
}