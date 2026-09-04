#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

int linearSearch(Array *arr, int target) {
    for(int i = 0; i < arr->size; i++) {
        if(arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array arr;
    initArray(&arr);
    int target = rand() % 100;
    int index = linearSearch(&arr, target);
    if(index != -1) {
        printf("Element %d found at index %d\n", target, index);
    } else {
        printf("Element %d not found\n", target);
    }
    return 0;
}