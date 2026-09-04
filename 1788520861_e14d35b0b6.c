#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

Array create_array() {
    Array arr;
    arr.size = 0;
    return arr;
}

void add_element(Array *arr, int element) {
    if (arr->size < ARRAY_SIZE) {
        arr->data[arr->size++] = element;
    }
}

int find_max(Array arr) {
    if (arr.size == 0) {
        return -1;
    }
    int max = arr.data[0];
    for (int i = 1; i < arr.size; i++) {
        if (arr.data[i] > max) {
            max = arr.data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Array arr = create_array();
    for (int i = 0; i < 15; i++) {
        add_element(&arr, rand() % 100);
    }
    int max = find_max(arr);
    printf("Max element in array: %d\n", max);
    return 0;
}