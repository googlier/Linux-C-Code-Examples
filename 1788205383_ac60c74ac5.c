#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void initializeArray(Array *arr) {
    srand(time(NULL));
    arr->length = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

int searchElement(Array *arr, int target) {
    for (int i = 0; i < arr->length; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array myArray;
    initializeArray(&myArray);
    int target = 42;
    int index = searchElement(&myArray, target);
    if (index != -1) {
        printf("Element %d found at index %d\n", target, index);
    } else {
        printf("Element %d not found\n", target);
    }
    return 0;
}