#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* data;
    int size;
} Array;

Array* create_array(int size) {
    Array* array = (Array*)malloc(sizeof(Array));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void fill_array_with_random(Array* array) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

int find_max(Array* array) {
    int max = array->data[0];
    for (int i = 1; i < array->size; i++) {
        if (array->data[i] > max) {
            max = array->data[i];
        }
    }
    return max;
}

void free_array(Array* array) {
    free(array->data);
    free(array);
}

int main() {
    Array* array = create_array(ARRAY_SIZE);
    fill_array_with_random(array);
    int max = find_max(array);
    printf("Max value in the array: %d\n", max);
    free_array(array);
    return 0;
}