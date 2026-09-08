#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

typedef struct {
    Array* array;
    int size;
} ArrayWrapper;

ArrayWrapper* createArrayWrapper(int size) {
    ArrayWrapper* wrapper = (ArrayWrapper*)malloc(sizeof(ArrayWrapper));
    wrapper->array = (Array*)malloc(sizeof(Array));
    wrapper->array->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        wrapper->array->data[i] = rand() % 100;
    }
    return wrapper;
}

void printArray(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubbleSort(Array* array) {
    int temp;
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    ArrayWrapper* wrapper = createArrayWrapper(SIZE);
    printf("Original Array: ");
    printArray(wrapper->array);
    bubbleSort(wrapper->array);
    printf("Sorted Array: ");
    printArray(wrapper->array);
    free(wrapper->array);
    free(wrapper);
    return 0;
}