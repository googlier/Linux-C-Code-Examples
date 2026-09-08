#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *array;
    int size;
} ArrayWrapper;

ArrayWrapper* createArray(int size) {
    ArrayWrapper *wrapper = (ArrayWrapper*)malloc(sizeof(ArrayWrapper));
    wrapper->array = (int*)malloc(size * sizeof(int));
    wrapper->size = size;
    for (int i = 0; i < size; i++) {
        wrapper->array[i] = rand() % 100;
    }
    return wrapper;
}

void printArray(ArrayWrapper *wrapper) {
    for (int i = 0; i < wrapper->size; i++) {
        printf("%d ", wrapper->array[i]);
    }
    printf("\n");
}

void insertSort(ArrayWrapper *wrapper) {
    for (int i = 1; i < wrapper->size; i++) {
        int key = wrapper->array[i];
        int j = i - 1;
        while (j >= 0 && wrapper->array[j] > key) {
            wrapper->array[j + 1] = wrapper->array[j];
            j = j - 1;
        }
        wrapper->array[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    ArrayWrapper *arr = createArray(SIZE);
    printf("Original Array: ");
    printArray(arr);
    insertSort(arr);
    printf("Sorted Array: ");
    printArray(arr);
    free(arr->array);
    free(arr);
    return 0;
}