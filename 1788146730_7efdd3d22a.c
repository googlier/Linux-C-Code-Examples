#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void populateArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void shuffleArray(Array *arr) {
    srand(time(0));
    for(int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int findMax(Array *arr) {
    int max = arr->data[0];
    for(int i = 1; i < arr->size; i++) {
        if(arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    Array *arr = createArray(ARRAY_SIZE);
    populateArray(arr);
    shuffleArray(arr);
    int max = findMax(arr);
    printf("Max element: %d\n", max);
    free(arr->data);
    free(arr);
    return 0;
}