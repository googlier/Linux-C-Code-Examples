#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = 0;
    return array;
}

void addElement(DynamicArray* array, int element) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size] = element;
        array->size++;
    }
}

void shuffleArray(DynamicArray* array) {
    srand(time(0));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

void printArray(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray* array = createDynamicArray();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, i);
    }
    shuffleArray(array);
    printArray(array);
    free(array);
    return 0;
}