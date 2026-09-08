#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

void initArray(Array *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
}

void fillArray(Array *array, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = min + rand() % (max - min + 1);
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int findMax(Array *array) {
    int max = array->data[0];
    for (int i = 1; i < array->size; i++) {
        if (array->data[i] > max) {
            max = array->data[i];
        }
    }
    return max;
}

int main() {
    Array array;
    initArray(&array, MAX_SIZE);
    fillArray(&array, 1, 100);
    printArray(&array);
    printf("Max value: %d\n", findMax(&array));
    free(array.data);
    return 0;
}