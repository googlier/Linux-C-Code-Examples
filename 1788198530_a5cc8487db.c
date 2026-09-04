#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} DynamicArray;

void initializeArray(DynamicArray *array) {
    array->count = 0;
}

int addElement(DynamicArray *array, int element) {
    if (array->count >= ARRAY_SIZE) return -1;
    array->data[array->count++] = element;
    return 0;
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DynamicArray myArray;
    initializeArray(&myArray);

    for (int i = 0; i < 15; i++) {
        int element = rand() % 100;
        if (addElement(&myArray, element) == -1) {
            printf("Array is full, cannot add more elements\n");
            break;
        }
    }

    printArray(&myArray);

    return 0;
}