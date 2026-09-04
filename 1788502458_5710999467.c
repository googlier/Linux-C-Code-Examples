#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
} Array;

Array create_array() {
    Array arr;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

int find_max(Array *arr) {
    int max = arr->data[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Array arr = create_array();
    int max = find_max(&arr);
    printf("Maximum element in array: %d\n", max);
    return 0;
}