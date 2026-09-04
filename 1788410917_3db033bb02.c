#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

void initArray(DynamicArray *array, int size) {
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
}

int linearSearch(DynamicArray *array, int target) {
    for (int i = 0; i < array->size; i++) {
        if (array->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    DynamicArray myArray;
    initArray(&myArray, ARRAY_SIZE);
    int target = rand() % 100;
    int result = linearSearch(&myArray, target);

    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}