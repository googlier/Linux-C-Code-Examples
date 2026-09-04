#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createArray(int size) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void addElement(DynamicArray *array, int element) {
    array->data = (int*)realloc(array->data, (array->size + 1) * sizeof(int));
    array->data[array->size] = element;
    array->size++;
}

int getElement(DynamicArray *array, int index) {
    if (index >= 0 && index < array->size) {
        return array->data[index];
    }
    return -1;
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    DynamicArray *array = createArray(5);

    for (int i = 0; i < 10; i++) {
        addElement(array, rand() % 100);
    }

    printf("Original array: ");
    printArray(array);

    for (int i = 0; i < array->size; i++) {
        int element = getElement(array, i);
        if (element % 2 == 0) {
            addElement(array, element * 2);
        }
    }

    printf("Modified array: ");
    printArray(array);

    destroyArray(array);

    return 0;
}