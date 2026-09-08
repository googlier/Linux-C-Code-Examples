#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    array->size = 0;
    return array;
}

void addElement(DynamicArray* array, int element) {
    if (array->size == ARRAY_SIZE) {
        printf("Array is full\n");
        return;
    }
    array->data[array->size++] = element;
}

void displayArray(DynamicArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void deleteDynamicArray(DynamicArray* array) {
    free(array->data);
    free(array);
}

int main() {
    srand(time(NULL));
    DynamicArray* array = createDynamicArray();
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(array, rand() % 100);
    }
    
    displayArray(array);
    
    deleteDynamicArray(array);
    
    return 0;
}