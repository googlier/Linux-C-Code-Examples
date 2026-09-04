#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void initializeArray(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    arr->length = ARRAY_SIZE;
}

int linearSearch(Array *arr, int target) {
    for (int i = 0; i < arr->length; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array arr;
    initializeArray(&arr);
    int target = rand() % 100;
    int result = linearSearch(&arr, target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }
    return 0;
}