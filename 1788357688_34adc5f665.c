#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void initArray(Array *arr, int size) {
    arr->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100 + 1;
    }
}

int search(Array *arr, int target) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array myArray;
    initArray(&myArray, 20);
    int target = 42;
    int index = search(&myArray, target);
    printf("Target %d found at index %d\n", target, index);
    return 0;
}