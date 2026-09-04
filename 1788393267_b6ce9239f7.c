#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

void initializeArray(Array *array) {
    array->count = ARRAY_SIZE;
    srand(time(NULL));
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(Array *array) {
    for(int i = 0; i < array->count; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Array *array) {
    for(int i = 0; i < array->count - 1; i++) {
        for(int j = 0; j < array->count - i - 1; j++) {
            if(array->data[j] > array->data[j + 1]) {
                swap(&array->data[j], &array->data[j + 1]);
            }
        }
    }
}

int main() {
    Array array;
    initializeArray(&array);
    printf("Original array: ");
    printArray(&array);
    bubbleSort(&array);
    printf("Sorted array: ");
    printArray(&array);
    return 0;
}