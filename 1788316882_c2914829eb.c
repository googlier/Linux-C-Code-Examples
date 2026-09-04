#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

void insert(Array *array, int value) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = value;
    } else {
        printf("Array is full!\n");
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array array;
    array.size = 0;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(&array, rand() % 100);
    }

    printf("Original Array: ");
    printArray(&array);

    qsort(array.data, array.size, sizeof(int), (int (*)(const void *, const void *))strcmp);

    printf("Sorted Array: ");
    printArray(&array);

    return 0;
}