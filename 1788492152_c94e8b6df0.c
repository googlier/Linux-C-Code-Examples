#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} RandomArray;

void initializeArray(RandomArray *array) {
    srand(time(NULL));
    array->count = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(RandomArray *array) {
    for (int i = 0; i < array->count - 1; i++) {
        for (int j = 0; j < array->count - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                swap(&array->data[j], &array->data[j + 1]);
            }
        }
    }
}

void printArray(RandomArray *array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    RandomArray array;
    initializeArray(&array);
    printf("Unsorted array: ");
    printArray(&array);
    bubbleSort(&array);
    printf("Sorted array: ");
    printArray(&array);
    return 0;
}