#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void fill_array(Array *arr, int start, int end) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % (end - start + 1) + start;
    }
    arr->size = ARRAY_SIZE;
}

int linear_search(Array *arr, int target) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array arr;
    int target = rand() % 100;

    fill_array(&arr, 1, 100);
    int index = linear_search(&arr, target);

    if (index != -1) {
        printf("Element %d found at index %d\n", target, index);
    } else {
        printf("Element %d not found\n", target);
    }

    return 0;
}