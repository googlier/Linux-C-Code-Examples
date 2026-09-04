#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    for(int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
    return array;
}

void sortArray(DynamicArray *array) {
    for(int i = 0; i < array->size - 1; i++) {
        for(int j = 0; j < array->size - i - 1; j++) {
            if(array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

void printArray(DynamicArray *array) {
    for(int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    printf("Original Array: ");
    printArray(array);
    sortArray(array);
    printf("Sorted Array: ");
    printArray(array);
    free(array->data);
    free(array);
    return 0;
}