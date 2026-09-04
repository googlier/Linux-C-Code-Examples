#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void populateArray(Array *arr) {
    srand(time(NULL));
    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
        arr->size++;
    }
}

int findMax(Array *arr) {
    if(arr->size == 0) return -1;
    int max = arr->data[0];
    for(int i = 1; i < arr->size; i++) {
        if(arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    Array arr;
    arr.size = 0;
    populateArray(&arr);
    int max = findMax(&arr);
    printf("Max element: %d\n", max);
    return 0;
}