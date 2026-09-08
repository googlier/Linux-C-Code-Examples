#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createArray(int initialSize) {
    DynamicArray *array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(initialSize * sizeof(int));
    array->size = initialSize;
    return array;
}

void addElement(DynamicArray *array, int element) {
    if (array->size == 0) {
        array->data = (int*)realloc(array->data, sizeof(int));
        array->data[0] = element;
        array->size = 1;
    } else {
        array->data = (int*)realloc(array->data, (array->size + 1) * sizeof(int));
        array->data[array->size] = element;
        array->size++;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void destroyArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(0));
    DynamicArray *array = createArray(0);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int randomElement = rand() % 100;
        addElement(array, randomElement);
    }
    printf("Random numbers: ");
    printArray(array);
    destroyArray(array);
    return 0;
}