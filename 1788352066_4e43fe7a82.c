#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

int linearSearch(Array *arr, int target) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array arr;
    initializeArray(&arr);
    int target = arr.data[rand() % ARRAY_SIZE];
    int index = linearSearch(&arr, target);
    printf("Target found at index: %d\n", index);
    return 0;
}