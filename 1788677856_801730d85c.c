#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int array[ARRAY_SIZE];
    int size;
} Array;

void fill_array(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->array[i] = rand() % 100;
    }
    arr->size = ARRAY_SIZE;
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int linear_search(Array *arr, int target) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->array[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array arr;
    fill_array(&arr);
    print_array(&arr);
    int target = rand() % 100;
    int index = linear_search(&arr, target);
    if (index != -1) {
        printf("Element %d found at index %d\n", target, index);
    } else {
        printf("Element %d not found\n", target);
    }
    return 0;
}