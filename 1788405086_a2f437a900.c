#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray *createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray *)malloc(sizeof(DynamicArray));
    array->array = (int *)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void addElement(DynamicArray *array, int element) {
    if (array->size == MAX_SIZE) {
        printf("Array is full\n");
        return;
    }
    array->array[array->size++] = element;
}

void shuffleArray(DynamicArray *array) {
    srand(time(0));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->array[i];
        array->array[i] = array->array[j];
        array->array[j] = temp;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->array[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray *array = createDynamicArray(10);
    for (int i = 0; i < 10; i++) {
        addElement(array, i + 1);
    }
    shuffleArray(array);
    printArray(array);
    free(array->array);
    free(array);
    return 0;
}