#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void destroy_array(Array* arr) {
    free(arr->data);
    free(arr);
}

void fill_array(Array* arr, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = min + rand() % (max - min + 1);
    }
}

int find_max(Array* arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    Array* arr = create_array(SIZE);
    fill_array(arr, 1, 1000);
    int max = find_max(arr);
    printf("Max value: %d\n", max);
    destroy_array(arr);
    return 0;
}