#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} Array;

void initializeArray(Array* array, int size) {
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
}

void fillArrayWithRandomNumbers(Array* array) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 1000;
    }
}

void sortArray(Array* array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = i + 1; j < array->size; j++) {
            if (array->data[i] > array->data[j]) {
                int temp = array->data[i];
                array->data[i] = array->data[j];
                array->data[j] = temp;
            }
        }
    }
}

int searchArray(Array* array, int target) {
    for (int i = 0; i < array->size; i++) {
        if (array->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array myArray;
    initializeArray(&myArray, ARRAY_SIZE);
    fillArrayWithRandomNumbers(&myArray);
    sortArray(&myArray);
    int target = myArray.data[ARRAY_SIZE / 2];
    int index = searchArray(&myArray, target);
    printf("Target %d found at index %d\n", target, index);
    free(myArray.data);
    return 0;
}