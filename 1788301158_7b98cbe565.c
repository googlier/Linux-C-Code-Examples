#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

void initializeArray(Array *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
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
    Array myArray;
    initializeArray(&myArray, 10);
    printf("Array: ");
    printArray(&myArray);
    int max = findMax(&myArray);
    printf("Max value: %d\n", max);
    free(myArray.data);
    return 0;
}