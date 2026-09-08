#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    array->size = ARRAY_SIZE;
    for(int i = 0; i < ARRAY_SIZE; i++) {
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
    DynamicArray *array = createDynamicArray();
    printf("Original Array: ");
    printArray(array);
    sortArray(array);
    printf("Sorted Array: ");
    printArray(array);
    free(array->data);
    free(array);
    return 0;
}