#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int size;
    int *data;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->data = (int*)malloc(size * sizeof(int));
    return arr;
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

void fill_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % MAX_NUM;
    }
}

int find_max(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int size = 10;
    Array *arr = create_array(size);
    fill_array(arr);
    int max = find_max(arr);
    printf("Max value in array: %d\n", max);
    destroy_array(arr);
    return 0;
}