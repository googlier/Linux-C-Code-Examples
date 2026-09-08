#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    return arr;
}

void fill_array(Array* arr, int min, int max) {
    srand(time(0));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % (max - min + 1) + min;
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
    int size = 10;
    Array* arr = create_array(size);
    fill_array(arr, 1, 100);
    int max_value = find_max(arr);
    printf("Max value: %d\n", max_value);
    free(arr);
    return 0;
}