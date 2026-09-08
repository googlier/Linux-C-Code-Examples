#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *array;
    int size;
} ArrayWrapper;

ArrayWrapper* createArray(int size) {
    ArrayWrapper *wrapper = (ArrayWrapper*)malloc(sizeof(ArrayWrapper));
    wrapper->array = (int*)malloc(size * sizeof(int));
    wrapper->size = size;
    return wrapper;
}

void fillArray(ArrayWrapper *wrapper) {
    for(int i = 0; i < wrapper->size; i++) {
        wrapper->array[i] = rand() % MAX;
    }
}

void bubbleSort(int *array, int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void printArray(int *array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = rand() % MAX + 1;
    ArrayWrapper *wrapper = createArray(size);
    fillArray(wrapper);
    printf("Original array: ");
    printArray(wrapper->array, wrapper->size);
    bubbleSort(wrapper->array, wrapper->size);
    printf("Sorted array: ");
    printArray(wrapper->array, wrapper->size);
    free(wrapper->array);
    free(wrapper);
    return 0;
}