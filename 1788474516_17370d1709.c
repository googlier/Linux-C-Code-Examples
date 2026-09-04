#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void initializeArray(Array *array) {
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
    array->length = ARRAY_SIZE;
}

int linearSearch(Array *array, int target) {
    for (int i = 0; i < array->length; i++) {
        if (array->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array myArray;
    initializeArray(&myArray);
    int target = myArray.data[rand() % myArray.length];
    int result = linearSearch(&myArray, target);
    printf("Target found at index: %d\n", result);
    return 0;
}